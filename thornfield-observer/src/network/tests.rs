use super::receiver::connect;
use tokio::net::{TcpListener, TcpStream};

#[tokio::test]
async fn test_tcp_connection() {
    let listener = TcpListener::bind("127.0.0.1:0")
        .await
        .expect("Failed to start test server");

    let address = listener.local_addr()
        .expect("Failed to get server address");

    let address_string = address.to_string();
    let client = connect(&address_string);
    let server = listener.accept();

    let (client_result, server_result) =
        tokio::join!(client, server);

    assert!(client_result.is_ok());
    assert!(server_result.is_ok());
}

#[tokio::test]
async fn test_receive_message() {
    use super::receiver::receive_message;
    use tokio::io::AsyncWriteExt;

    // Start a temporary TCP server
    let listener = TcpListener::bind("127.0.0.1:0")
        .await
        .expect("Failed to start test server");

    let address = listener.local_addr()
        .expect("Failed to get server address");

    // Connect the client
    let mut client = TcpStream::connect(address)
        .await
        .expect("Failed to connect");

    // Accept the connection
    let (mut server, _) = listener.accept()
        .await
        .expect("Failed to accept connection");

    // Send a test message
    server
        .write_all(b"Hello Thornfield")
        .await
        .expect("Failed to send message");

    // Receive the message
    let message = receive_message(&mut client)
        .await
        .expect("Failed to receive message");

    assert_eq!(message, "Hello Thornfield");
}