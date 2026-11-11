use crate::telemetry::EventInfo;
use eframe::egui;

pub fn render_event_log(ui: &mut egui::Ui, events: &[EventInfo]) {
    ui.heading("Event Log");
    if events.is_empty() {
        ui.label("No events available");
    } else {
        for event in events {
            ui.label(format!("#{}: {}", event.sequence, event.message));
        }
    }
}
