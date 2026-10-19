use crate::telemetry::{TelemetryError, TelemetrySnapshot, parse_snapshot};
use tokio::io::{AsyncBufReadExt, BufReader};
use tokio::net::TcpStream;

#[derive(Debug)]
pub enum ReceiveError {
    Io(std::io::Error),
    Telemetry(TelemetryError),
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

pub async fn receive_snapshot(
    reader: &mut BufReader<TcpStream>,
) -> Result<TelemetrySnapshot, ReceiveError> {
    let line = receive_line(reader).await.map_err(ReceiveError::Io)?;

    let snapshot = parse_snapshot(&line).map_err(ReceiveError::Telemetry)?;

    Ok(snapshot)
}
