use crate::telemetry::AgentInfo;
use eframe::egui;

pub fn render_agent_details(ui: &mut egui::Ui, agent: Option<&AgentInfo>) {
    ui.heading("Agent Details");
    if let Some(agent_info) = agent {
        ui.label(format!("ID: {}", agent_info.id));
        ui.label(format!(
            "Position: {},{}",
            agent_info.grid_x, agent_info.grid_y
        ));
        ui.label(format!("Direction: {:?}", agent_info.direction));

        if agent_info.inventory.is_empty() {
            ui.label("Inventory: Empty");
        } else {
            let mut entries: Vec<_> = agent_info.inventory.iter().collect();

            entries.sort_by_key(|(crop, _)| *crop);

            for (crop, quantity) in entries {
                ui.label(format!("{}: {}", crop, quantity));
            }
        }

        ui.label(format!("Controller: {}", agent_info.controller));
        ui.label(format!(
            "Pathfinding algorithm: {}",
            agent_info.pathfinding.algorithm
        ));
        ui.label(format!("Path found: {}", agent_info.pathfinding.found));
        ui.label(format!(
            "Planned steps: {}",
            agent_info.pathfinding.planned_steps
        ));
        ui.label(format!(
            "Remaining steps: {}",
            agent_info.pathfinding.remaining_steps
        ));
        ui.label(format!(
            "Discovered nodes: {}",
            agent_info.pathfinding.discovered_count
        ));
        ui.separator();
    } else {
        ui.label("Select an agent to view details.");
    };
}
