use crate::telemetry::AgentInfo;
use eframe::egui;

pub fn render_agents(ui: &mut egui::Ui, agents: &[AgentInfo]) {
    ui.heading("Agents");

    if agents.is_empty() {
        ui.label("No agents available");
    } else {
        ui.label(format!("Agent Count: {}", agents.len()));
        for agent in agents {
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
    }
}
