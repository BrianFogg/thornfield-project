use eframe::egui::{self};
use crate::telemetry::{AgentInfo, Direction, EventInfo, Season, WorldInfo, PathfindingInfo};

pub struct ObserverApp {
    pub world: WorldInfo,
    pub agent: AgentInfo,
    pub events: Vec<EventInfo>,
    pub connection_status: ConnectionStatus,
}

#[derive(Debug)]
pub enum ConnectionStatus {
    Connected,
    Disconnected,
}

impl Default for ObserverApp {
    fn default() -> Self {
        Self {
            world: WorldInfo {
                day: 4,
                season: Season::Spring,
                width: 24,
                height: 16,
            },
            agent: AgentInfo {
                id: 1,
                grid_x: 7,
                grid_y: 7,
                direction: Direction::Down,
                wheat:3,
                controller:"human".to_string(),
                goal:None,
                pathfinding: PathfindingInfo{
                    algorithm:"astar".to_string(),
                    found: true,
                    active: false,
                    planned_steps: 8,
                    remaining_steps: 0,
                    discovered_count: 23
                }
            },
            events: vec![
                EventInfo{
                    sequence: 1,
                    message: "Agent spawned at (7,7)".to_string()
                },
                EventInfo{
                    sequence: 2,
                    message: "Agent moved right".to_string()
                },
                EventInfo{
                    sequence: 3,
                    message: "Agent tilled soil".to_string()
                }
            ],
            connection_status:ConnectionStatus::Disconnected,
        }
    }
}

impl eframe::App for ObserverApp{
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame){
        ui.heading("THORNFIELD OBSERVER");
        match self.connection_status {
            ConnectionStatus::Connected => {
                ui.label("CONNECTED");
            }
            ConnectionStatus::Disconnected => {
                ui.label("OFFLINE / MOCK DATA");
            }
        }
        ui.separator();

        ui.heading("World");
        ui.label(format!("Day: {}", self.world.day));
        ui.label(format!("Season: {:?}", self.world.season));
        ui.label(format!("Map Size: {} x {}", self.world.width,self.world.height));
        ui.separator();

        ui.heading("Agent");
        ui.label(format!("ID: {}", self.agent.id));
        ui.label(format!("Position: ({}, {})", self.agent.grid_x, self.agent.grid_y));
        ui.label(format!("Direction: {:?}", self.agent.direction));
        ui.label(format!("Wheat: {}", self.agent.wheat));
        ui.separator();

        ui.heading("Event Log");
        for event in &self.events {
            ui.label(format!("#{}: {}", event.sequence, event.message));
        }

    }
}