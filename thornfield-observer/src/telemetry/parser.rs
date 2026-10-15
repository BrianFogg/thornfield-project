use crate::telemetry::{TelemetrySnapshot};

#[derive(Debug)]
pub(super) enum TelemetryError{
    InvalidJson,
    InvalidProtocol,
    UnsupportedVersion,
    UnsupportedMessageType
}

pub(super) fn parse_snapshot(json: &str) -> Result<TelemetrySnapshot, TelemetryError> {
    match serde_json::from_str::<TelemetrySnapshot>(json) {
        Ok(snapshot) => {
            if snapshot.protocol != "thornfield-telemetry" {
                Err(TelemetryError::InvalidProtocol)
            } else if snapshot.version != 1 {
                Err(TelemetryError::UnsupportedVersion)
            } else if snapshot.message_type != "snapshot" {
                Err(TelemetryError::UnsupportedMessageType)
            } else {
                Ok(snapshot)
            }
        },
        Err(_) => Err(TelemetryError::InvalidJson),
    }
}