use crate::network::listener::run_listener;
use crate::network::status::ConnectionStatus;
use crate::telemetry::{AgentInfo, EventInfo,TelemetryMap, TelemetrySnapshot, WorldInfo};
use crate::ui::{
    render_agent_details, render_agents, render_event_log, render_header, render_world,
};
use eframe::egui;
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
    pub selected_agent_id: Option<u32>,
    pub map: Option<TelemetryMap>,
    pub map_rx: Receiver<TelemetryMap>,
    pub session_id: Option<String>,
    pub last_event_sequence: u32,
}

impl Default for ObserverApp {
    fn default() -> Self {
        let (snapshot_tx, snapshot_rx) = mpsc::channel::<TelemetrySnapshot>();
        let (map_tx, map_rx) = mpsc::channel::<TelemetryMap>();
        let (status_tx, status_rx) = mpsc::channel::<ConnectionStatus>();
        let _runtime = Runtime::new().expect("Failed to create Tokio runtime");

        _runtime.spawn(async move {
            run_listener(snapshot_tx, map_tx, status_tx).await;
        });
        Self {
            world: None,
            agents: Vec::new(),
            events: Vec::new(),
            connection_status: ConnectionStatus::Disconnected,
            snapshot_rx,
            _runtime,
            status_rx,
            selected_agent_id: None,
            map: None,
            map_rx,
            session_id: None,
            last_event_sequence: 0,
        }
    }
}

impl eframe::App for ObserverApp {
    fn ui(&mut self, ui: &mut egui::Ui, _frame: &mut eframe::Frame) {
        ui.ctx().request_repaint_after(Duration::from_millis(100));

        while let Ok(snapshot) = self.snapshot_rx.try_recv() {

            if self.session_id.as_deref() != Some(snapshot.session_id.as_str()) {
                self.session_id = Some(snapshot.session_id.clone());
                self.last_event_sequence = 0;
                self.events.clear();
            }

            // Process events
            for event in snapshot.events {
                if event.sequence > self.last_event_sequence {
                    self.last_event_sequence = event.sequence;
                    self.events.push(event);
                }
            }

            // Only keep 7 events
            if self.events.len() > 7 {
                let excess = self.events.len() - 7;
                self.events.drain(0..excess);
            }

            // Update World and Agent
            self.world = Some(snapshot.world);
            self.agents = snapshot.agents;

            if let Some(id) = self.selected_agent_id {
                if !self.agents.iter().any(|agent| agent.id == id) {
                    self.selected_agent_id = None;
                }
            }
        }

        while let Ok(map) = self.map_rx.try_recv() {
            self.map = Some(map);
        }

        while let Ok(status) = self.status_rx.try_recv() {
            self.connection_status = status;
        }

        //Header View
        egui::Panel::top("observer_header")
            .resizable(false)
            .show(ui, |ui| {
                render_header(ui, self.connection_status);
            });

        //Agent View
        egui::Panel::left("observer_agents")
            .resizable(true)
            .default_size(250.0)
            .show(ui, |ui| {
                render_agents(ui, &self.agents, &mut self.selected_agent_id);
                ui.take_available_width();
            });

        let selected_agent = self
            .selected_agent_id
            .and_then(|id| self.agents.iter().find(|agent| agent.id == id));

        //Agent Details View
        egui::Panel::right("observer_agent_details")
            .resizable(true)
            .default_size(280.0)
            .show(ui, |ui| {
                render_agent_details(ui, selected_agent);
                ui.take_available_width();
            });

        //Event View
        egui::Panel::bottom("observer_events")
            .resizable(true)
            .default_size(160.0)
            .show(ui, |ui| {
                render_event_log(ui, &self.events);
                ui.take_available_height();
            });

        //World view
        egui::CentralPanel::default().show(ui, |ui| {
            render_world(
                ui,
                self.map.as_ref(),
                &self.agents,
                self.selected_agent_id,
            );
        });
    }
}
