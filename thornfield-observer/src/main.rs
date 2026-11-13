mod app;
mod network;
mod telemetry;
mod ui;

use app::ObserverApp;
use eframe::{egui, NativeOptions};

fn main() -> eframe::Result {
    let options = eframe::NativeOptions {
        viewport: egui::ViewportBuilder::default()
            .with_inner_size([1440.0, 800.0])
            .with_min_inner_size([1000.0, 650.0]),
        centered: true,
        ..Default::default()
    };

    eframe::run_native(
        "Thornfield Observer",
        options,
        Box::new(|_cc| Ok(Box::new(ObserverApp::default()))),
    )
}
