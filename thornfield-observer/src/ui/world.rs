use crate::telemetry::WorldInfo;
use eframe::egui;

pub fn render_world(ui: &mut egui::Ui, world: Option<&WorldInfo>) {
    ui.heading("World");
    if let Some(world) = world {
        ui.label(format!("Day: {}", world.day));
        ui.label(format!("Season: {:?}", world.season));
        ui.label(format!("Map Size: {} x {}", world.width, world.height));
    } else {
        ui.label("Waiting for world telemetry...");
    };
    ui.separator();
}
