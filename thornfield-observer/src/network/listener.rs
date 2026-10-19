use crate::network::receiver::receive_snapshot;
use crate::telemetry::TelemetrySnapshot;
use std::sync::mpsc::Sender;
use tokio::io::BufReader;
use tokio::net::TcpListener;

pub async fn run_listener(snapshot_tx: Sender<TelemetrySnapshot>) {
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
                    println!(
                        "Protocol: {} | World Day: {} | Number of Agents: {}",
                        snapshot.protocol,
                        snapshot.world.day,
                        snapshot.agents.len()
                    );
                    if let Err(error) = snapshot_tx.send(snapshot) {
                        eprintln!("Failed to send snapshot: {error:?}");
                        return;
                    }
                }
                Err(error) => {
                    eprintln!("Failed to receive telemetry snapshot: {error:?}");
                    break;
                }
            }
        }
    }
}
