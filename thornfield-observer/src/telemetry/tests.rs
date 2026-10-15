use super::parser::{parse_snapshot, TelemetryError};

#[test]
fn test_parse_snapshot() {
    let json = r#"
    {
        "protocol": "thornfield-telemetry",
        "version": 1,
        "type": "snapshot",
        "world": {
            "width": 24,
            "height": 16,
            "day": 4,
            "season": "Spring"
        },
        "agents": [
            {
                "id": 1,
                "grid_x": 7,
                "grid_y": 7,
                "direction": "Down",
                "wheat": 3,
                "controller": "human",
                "goal": null,
                "pathfinding": {
                    "algorithm": "astar",
                    "found": true,
                    "active": false,
                    "planned_steps": 8,
                    "remaining_steps": 0,
                    "discovered_count": 23
                }
            }
        ]
    }
    "#;

    let snapshot = parse_snapshot(json)
        .expect("Failed to parse Thornfield snapshot");

    assert_eq!(snapshot.version, 1);
    assert_eq!(snapshot.protocol, "thornfield-telemetry");
    assert_eq!(snapshot.world.day,4);
    assert_eq!(snapshot.world.width,24);
    assert_eq!(snapshot.agents.len(),1);
    assert_eq!(snapshot.agents[0].pathfinding.planned_steps,8);
}

#[test]
fn test_invalid_snapshot() {
    let json = 
    r#"{
        sdfhrsrysywerywrywyweryerysdfhsrh
    }"#;

    let snapshot = parse_snapshot(json);
    assert!(snapshot.is_err());
}

#[test]
fn test_protocol_validation() {
    let base = serde_json::json!({
        "protocol": "thornfield-telemetry",
        "version": 1,
        "type": "snapshot",
        "world": {
            "width": 24,
            "height": 16,
            "day": 4,
            "season": "Spring"
        },
        "agents": []
    });

    // Valid protocol
    assert!(parse_snapshot(&base.to_string()).is_ok());

    // Invalid protocol name
    let mut invalid = base.clone();
    invalid["protocol"] = serde_json::json!("other-telemetry");
    assert!(matches!(
        parse_snapshot(&invalid.to_string()),
        Err(TelemetryError::InvalidProtocol)
    ));

    // Unsupported version
    let mut invalid = base.clone();
    invalid["version"] = serde_json::json!(2);
    assert!(matches!(
        parse_snapshot(&invalid.to_string()),
        Err(TelemetryError::UnsupportedVersion)
    ));

    // Unsupported message type
    let mut invalid = base.clone();
    invalid["type"] = serde_json::json!("event");
    assert!(matches!(
        parse_snapshot(&invalid.to_string()),
        Err(TelemetryError::UnsupportedMessageType)
    ));
}