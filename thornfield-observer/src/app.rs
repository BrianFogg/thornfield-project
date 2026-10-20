use crate::network::listener::run_listener;
use crate::network::status::ConnectionStatus;
use crate::telemetry::{AgentInfo, EventInfo, TelemetrySnapshot, WorldInfo};
use eframe::egui::{self};
use std::sync::mpsc::{self, Receiver};
use std::time::Duration;
use tokio::runtime::Runtime;

pub struct ObserverApp {
    pub world: Option<WorldInfo>,
    pub agents: Vec<AgentInfo>,
    pub events: Vec<EventInfo>,
    pub connection_status: ConnectionStatus,
    pub snapshot_rx: Receiver<TelemetrySnapshot>,
    pub _runtime: Runtime,
    pub status_rx: Receiver<ConnectionStatus>,
}

impl Default for ObserverApp {
    fn default() -> Self {
        let (snapshot_tx, snapshot_rx) = mpsc::channel::<TelemetrySnapshot>();
        let (status_tx, status_rx) = mpsc::channel::<ConnectionStatus>();
        let _runtime = Runtime::new().expect("Failed to create Tokio runtime");

        _runtime.spawn(async move {
            run_listener(snapshot_tx, status_tx).await;
        });
        Self {
            world: None,
            agents: Vec::new(),
            events: Vec::new(),
            connection_status: ConnectionStatus::Disconnected,
            snapshot_rx,
            _runtime,
            status_rx,
        }
    }
}

impl eframe::App for ObserverApp {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        ui.ctx().request_repaint_after(Duration::from_millis(100));

        while let Ok(snapshot) = self.snapshot_rx.try_recv() {
            self.world = Some(snapshot.world);
            self.agents = snapshot.agents;
        }

        while let Ok(status) = self.status_rx.try_recv() {
            self.connection_status = status;
        }

        ui.heading("THORNFIELD OBSERVER");
        match self.connection_status {
            ConnectionStatus::Connected => {
                ui.label("CONNECTED");
            }
            ConnectionStatus::Disconnected => {
                ui.label("DISCONNECTED / LAST KNOWN STATE");
            }
        }
        ui.separator();

        ui.heading("World");
        if let Some(world) = &self.world {
            ui.label(format!("Day: {}", world.day));
            ui.label(format!("Season: {:?}", world.season));
            ui.label(format!("Map Size: {} x {}", world.width, world.height));
        } else {
            ui.label("Waiting for world telemetry...");
        };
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
