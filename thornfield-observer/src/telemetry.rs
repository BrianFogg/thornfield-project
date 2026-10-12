use serde::{Serialize, Deserialize};

#[derive(Serialize, Deserialize)]
pub struct WorldInfo{
    pub day:u32,
    pub season:Season,
    pub width:u32,
    pub height:u32
}

#[derive(Serialize, Deserialize)]
pub struct AgentInfo{
    pub id: u32,
    pub grid_x: i32,
    pub grid_y: i32,
    pub direction:Direction,
    pub wheat: u32
}

#[derive(Serialize, Deserialize)]
pub struct EventInfo{
    pub sequence: u32,
    pub message: String,
}

#[derive(Debug, Serialize, Deserialize)]
pub enum Season{
    Spring,
    Summer, 
    Autumn,
    Winter
}

#[derive(Debug, Serialize, Deserialize)]
pub enum Direction{
    Up,
    Down, 
    Left,
    Right
}