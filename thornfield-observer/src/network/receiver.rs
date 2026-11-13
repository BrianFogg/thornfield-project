use crate::telemetry::{
    TelemetryError, TelemetryMap, TelemetrySnapshot, parse_map, parse_snapshot,
};
use tokio::io::{AsyncBufReadExt, BufReader};
use tokio::net::TcpStream;

#[derive(Debug)]
pub enum ReceiveError {
    Io(std::io::Error),
    Telemetry(TelemetryError),
}

pub enum TelemetryMessage {
    Snapshot(TelemetrySnapshot),
    Map(TelemetryMap),
}

pub async fn connect(address: &str) -> Result<(), std::io::Error> {
    let _stream = TcpStream::connect(address).await?;
    Ok(())
}

pub async fn receive_line(reader: &mut BufReader<TcpStream>) -> Result<String, std::io::Error> {
    let mut line = String::new();

    let bytes_read = reader.read_line(&mut line).await?;
    if bytes_read == 0 || !line.ends_with("\n") {
        return Err(std::io::Error::new(
            std::io::ErrorKind::UnexpectedEof,
            "Connection closed before a complete message",
        ));
    }
    Ok(line)
}

pub async fn receive_message(
    reader: &mut BufReader<TcpStream>,
) -> Result<TelemetryMessage, ReceiveError> {
    let line = receive_line(reader).await.map_err(ReceiveError::Io)?;

    let message: serde_json::Value = serde_json::from_str(&line)
        .map_err(|_| ReceiveError::Telemetry(TelemetryError::InvalidJson))?;

    return match message["type"].as_str() {
        Some("map") => parse_map(&line)
            .map(TelemetryMessage::Map)
            .map_err(ReceiveError::Telemetry),
        Some("snapshot") => parse_snapshot(&line)
            .map(TelemetryMessage::Snapshot)
            .map_err(ReceiveError::Telemetry),
        _ => Err(ReceiveError::Telemetry(
            TelemetryError::UnsupportedMessageType,
        )),
    };
}
