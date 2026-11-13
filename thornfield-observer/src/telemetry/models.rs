use serde::{Deserialize, Serialize};
use std::collections::HashMap;

#[derive(Debug, Serialize, Deserialize)]
pub struct WorldInfo {
    pub day: u32,
    pub season: Season,
    pub width: u32,
    pub height: u32,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct GoalInfo {
    pub x: i32,
    pub y: i32,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct AgentInfo {
    pub id: u32,
    pub grid_x: i32,
    pub grid_y: i32,
    pub direction: Direction,
    pub inventory: HashMap<String, u32>,
    pub controller: String,
    pub goal: Option<GoalInfo>,
    pub pathfinding: PathfindingInfo,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct EventInfo {
    pub sequence: u32,
    pub message: String,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct PathfindingInfo {
    pub algorithm: String,
    pub found: bool,
    pub active: bool,
    pub planned_steps: u32,
    pub remaining_steps: u32,
    pub discovered_count: u32,
}

#[derive(Debug, Serialize, Deserialize)]
pub enum Season {
    Spring,
    Summer,
    Autumn,
    Winter,
}

#[derive(Debug, Serialize, Deserialize)]
pub enum Direction {
    Up,
    Down,
    Left,
    Right,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct TelemetrySnapshot {
    pub protocol: String,
    pub version: u32,

    #[serde(rename = "type")]
    pub message_type: String,

    #[serde(default)]
    pub session_id: String,
    
    pub world: WorldInfo,
    pub agents: Vec<AgentInfo>,
    #[serde(default)]
    pub events: Vec<EventInfo>,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct TelemetryMapObject {
    pub r#type: String,
    pub footprint_width: u32,
    pub footprint_height: u32,
    pub local_x: i32,
    pub local_y: i32,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct TelemetryMapWorld {
    pub width: u32,
    pub height: u32,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct TelemetryMapTile {
    pub r#type: String,
    pub crop: Option<String>,
    pub world_object: Option<TelemetryMapObject>,
}

#[derive(Debug, Serialize, Deserialize)]
pub struct TelemetryMap {
    pub protocol: String,
    pub version: u32,
    pub r#type: String,
    pub world: TelemetryMapWorld,
    pub tiles: Vec<TelemetryMapTile>,
}
