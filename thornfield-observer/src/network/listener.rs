use crate::network::receiver::{ReceiveError, receive_snapshot};
use crate::network::status::ConnectionStatus;
use crate::telemetry::TelemetrySnapshot;
use std::io::ErrorKind;
use std::sync::mpsc::Sender;
use tokio::io::BufReader;
use tokio::net::TcpListener;

pub async fn run_listener(
    snapshot_tx: Sender<TelemetrySnapshot>,
    status_tx: Sender<ConnectionStatus>,
) {
    println!("Thornfield telemetry task started");
    let listener = match TcpListener::bind("127.0.0.1:7878").await {
        Ok(listener) => {
            println!("Observer is listening on port 7878");
            listener
        }
        Err(error) => {
            eprintln!("Failed to start telemetry listener: {error}");
            return;
        }
    };

    loop {
        let (stream, _address) = match listener.accept().await {
            Ok((stream, address)) => {
                println!("Telemetry client connected: {address}");
                if let Err(error) = status_tx.send(ConnectionStatus::Connected) {
                    eprintln!("Connection status encountered an error: {error:?}");
                    return;
                }
                (stream, address)
            }
            Err(error) => {
                eprintln!("Failed to accept telemetry connection: {error}");
                return;
            }
        };

        let mut reader = BufReader::new(stream);

        loop {
            let snapshot = receive_snapshot(&mut reader).await;

            match snapshot {
                Ok(snapshot) => {
                    if let Err(error) = snapshot_tx.send(snapshot) {
                        eprintln!("Failed to send snapshot: {error:?}");
                        return;
                    }
                }

                Err(error) => {
                    match error {
                        ReceiveError::Io(io_error)
                            if io_error.kind() == ErrorKind::UnexpectedEof =>
                        {
                            println!("Telemetry client disconnected");
                        }

                        other_error => {
                            eprintln!("Failed to receive telemetry snapshot: {other_error:?}");
                        }
                    }

                    break;
                }
            }
        }
        if let Err(error) = status_tx.send(ConnectionStatus::Disconnected) {
            eprintln!("Failed to send disconnect status: {error:?}");
            return;
        }
    }
}
