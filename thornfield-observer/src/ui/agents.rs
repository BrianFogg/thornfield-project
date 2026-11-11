use crate::telemetry::AgentInfo;
use crate::ui::agent_color;
use eframe::egui;

pub fn render_agents(ui: &mut egui::Ui, agents: &[AgentInfo], selected_agent_id: &mut Option<u32>) {
    ui.heading("Agents");

    if agents.is_empty() {
        ui.label("No agents available");
    } else {
        ui.label(format!("Agent Count: {}", agents.len()));
        for agent in agents {
            let is_selected = *selected_agent_id == Some(agent.id);

            ui.horizontal(|ui| {
                let color = agent_color(agent.id);
                let (rect, _) = ui.allocate_exact_size(
                    egui::vec2(12.0, 32.0),
                    egui::Sense::hover(),
                );

                ui.painter().circle_filled(
                    rect.center(),
                    5.0,
                    color,
                );

                let row = egui::Button::selectable(
                    is_selected,
                    format!("Agent {}", agent.id),
                );

                if ui.add_sized([ui.available_width(), 32.0], row).clicked() {
                    *selected_agent_id = Some(agent.id);
                }
            });
        }
    }
}
