use crate::network::listener::run_listener;
use crate::network::status::ConnectionStatus;
use crate::telemetry::{
    AgentInfo, Direction, EventInfo, PathfindingInfo, Season, TelemetrySnapshot, WorldInfo,
};
use eframe::egui::{self};
use std::sync::mpsc::{self, Receiver};
use tokio::runtime::Runtime;

pub struct ObserverApp {
    pub world: WorldInfo,
    pub agents: Vec<AgentInfo>,
    pub events: Vec<EventInfo>,
    pub connection_status: ConnectionStatus,
    pub snapshot_rx: Receiver<TelemetrySnapshot>,
    pub _runtime: Runtime,
}

impl Default for ObserverApp {
    fn default() -> Self {
        let (snapshot_tx, snapshot_rx) = mpsc::channel::<TelemetrySnapshot>();
        let _runtime = Runtime::new().expect("Failed to create Tokio runtime");

        _runtime.spawn(async move {
            run_listener(snapshot_tx).await;
        });
        Self {
            world: WorldInfo {
                day: 4,
                season: Season::Spring,
                width: 24,
                height: 16,
            },
            agents: vec![AgentInfo {
                id: 1,
                grid_x: 7,
                grid_y: 7,
                direction: Direction::Down,
                wheat: 3,
                controller: "human".to_string(),
                goal: None,
                pathfinding: PathfindingInfo {
                    algorithm: "astar".to_string(),
                    found: true,
                    active: false,
                    planned_steps: 8,
                    remaining_steps: 0,
                    discovered_count: 23,
                },
            }],
            events: vec![
                EventInfo {
                    sequence: 1,
                    message: "Agent spawned at (7,7)".to_string(),
                },
                EventInfo {
                    sequence: 2,
                    message: "Agent moved right".to_string(),
                },
                EventInfo {
                    sequence: 3,
                    message: "Agent tilled soil".to_string(),
                },
            ],
            connection_status: ConnectionStatus::Disconnected,
            snapshot_rx,
            _runtime,
        }
    }
}

impl eframe::App for ObserverApp {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        if let Ok(snapshot) = self.snapshot_rx.try_recv() {
            println!(
                "Protocol: {} | World Day: {} | Number of Agents: {}",
                snapshot.protocol,
                snapshot.world.day,
                snapshot.agents.len()
            );
            self.world = snapshot.world;
            self.agents = snapshot.agents;
        }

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
        ui.label(format!(
            "Map Size: {} x {}",
            self.world.width, self.world.height
        ));
        ui.separator();

        ui.heading("Agents");
        ui.label(format!("Agent Count: {}", self.agents.len()));
        for agent in &self.agents {
            ui.label(format!("Agent ID: {}", agent.id));
            ui.label(format!("Position: {},{}", agent.grid_x, agent.grid_y));
            ui.label(format!("Direction: {:?}", agent.direction));
            ui.label(format!("Wheat: {}", agent.wheat));
            ui.label(format!("Controller: {}", agent.controller));
            ui.label(format!(
                "Pathfinding algorithm: {}",
                agent.pathfinding.algorithm
            ));
            ui.label(format!("Path found: {}", agent.pathfinding.found));
            ui.label(format!(
                "Planned steps: {}",
                agent.pathfinding.planned_steps
            ));
            ui.label(format!(
                "Remaining steps: {}",
                agent.pathfinding.remaining_steps
            ));
            ui.label(format!(
                "Discovered nodes: {}",
                agent.pathfinding.discovered_count
            ));
            ui.separator();
        }

        ui.heading("Event Log");
        for event in &self.events {
            ui.label(format!("#{}: {}", event.sequence, event.message));
        }
    }
}
