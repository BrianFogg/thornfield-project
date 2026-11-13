use crate::telemetry::TelemetryMap;
use crate::telemetry::TelemetrySnapshot;

#[derive(Debug)]
pub enum TelemetryError {
    InvalidJson,
    InvalidProtocol,
    UnsupportedVersion,
    UnsupportedMessageType,
}

pub fn parse_snapshot(json: &str) -> Result<TelemetrySnapshot, TelemetryError> {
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
        }
        Err(_) => Err(TelemetryError::InvalidJson),
    }
}

pub fn parse_map(line: &str) -> Result<TelemetryMap, TelemetryError> {
    match serde_json::from_str::<TelemetryMap>(line) {
        Ok(map) => {
            if map.protocol != "thornfield-telemetry" {
                Err(TelemetryError::InvalidProtocol)
            } else if map.version != 2 {
                Err(TelemetryError::UnsupportedVersion)
            } else if map.r#type != "map" {
                Err(TelemetryError::UnsupportedMessageType)
            } else {
                Ok(map)
            }
        }
        Err(_) => Err(TelemetryError::InvalidJson),
    }
}
