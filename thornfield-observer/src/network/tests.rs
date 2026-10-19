use super::receiver::{ReceiveError, receive_snapshot};
use tokio::io::{AsyncWriteExt, BufReader};
use tokio::net::{TcpListener, TcpStream};

// A valid protocol v1 snapshot matching our agreed C++ telemetry schema.
const VALID_SNAPSHOT: &str = r#"{"protocol":"thornfield-telemetry","version":1,"type":"snapshot","world":{"width":24,"height":16,"day":4,"season":"Spring"},"agents":[{"id":1,"grid_x":7,"grid_y":7,"direction":"Down","wheat":3,"controller":"human","goal":null,"pathfinding":{"algorithm":"astar","found":true,"active":false,"planned_steps":8,"remaining_steps":0,"discovered_count":23}}]}"#;

async fn connected_pair() -> (TcpStream, TcpStream) {
    let listener = TcpListener::bind("127.0.0.1:0")
        .await
        .expect("Failed to bind test listener");

    let address = listener
        .local_addr()
        .expect("Failed to read listener address");

    let client = TcpStream::connect(address)
        .await
        .expect("Failed to connect client");

    let (server, _) = listener
        .accept()
        .await
        .expect("Failed to accept connection");

    (client, server)
}

#[tokio::test]
async fn receives_valid_snapshots_from_one_connection() {
    let (client, mut server) = connected_pair().await;

    // Two complete JSON messages over the same TCP connection.
    let messages = format!("{VALID_SNAPSHOT}\n{VALID_SNAPSHOT}\n");

    server
        .write_all(messages.as_bytes())
        .await
        .expect("Failed to send snapshots");

    let mut reader = BufReader::new(client);

    let first = receive_snapshot(&mut reader)
        .await
        .expect("First snapshot should be valid");

    let second = receive_snapshot(&mut reader)
        .await
        .expect("Second snapshot should be valid");

    assert_eq!(first.protocol, "thornfield-telemetry");
    assert_eq!(first.version, 1);
    assert_eq!(first.world.width, 24);
    assert_eq!(first.agents.len(), 1);
    assert_eq!(first.agents[0].id, 1);

    assert_eq!(second.world.day, 4);
    assert_eq!(second.agents[0].pathfinding.discovered_count, 23);
}

#[tokio::test]
async fn rejects_invalid_json() {
    let (client, mut server) = connected_pair().await;

    server
        .write_all(b"{invalid json}\n")
        .await
        .expect("Failed to send invalid JSON");

    let mut reader = BufReader::new(client);

    let result = receive_snapshot(&mut reader).await;

    assert!(
        matches!(result, Err(ReceiveError::Telemetry(_))),
        "Invalid JSON must produce a telemetry error"
    );
}

#[tokio::test]
async fn rejects_incomplete_message_on_disconnect() {
    let (client, mut server) = connected_pair().await;

    // Valid JSON but deliberately missing the newline delimiter.
    server
        .write_all(VALID_SNAPSHOT.as_bytes())
        .await
        .expect("Failed to send incomplete message");

    // Closing the connection forces read_line() to encounter EOF.
    drop(server);

    let mut reader = BufReader::new(client);

    let result = receive_snapshot(&mut reader).await;

    assert!(
        matches!(
            result,
            Err(ReceiveError::Io(ref error))
                if error.kind() == std::io::ErrorKind::UnexpectedEof
        ),
        "Message without a newline must produce UnexpectedEof"
    );
}
