use crate::network::status::ConnectionStatus;
use eframe::egui;

pub fn render_header(ui: &mut egui::Ui, status: ConnectionStatus) {
    ui.heading("THORNFIELD OBSERVER");
    match status {
        ConnectionStatus::Connected => {
            ui.label("CONNECTED");
        }
        ConnectionStatus::Disconnected => {
            ui.label("DISCONNECTED / LAST KNOWN STATE");
        }
    }
}
