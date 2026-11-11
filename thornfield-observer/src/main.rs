mod app;
mod network;
mod telemetry;
mod ui;

use app::ObserverApp;
use eframe::NativeOptions;

fn main() -> eframe::Result {
    let options = NativeOptions::default();

    eframe::run_native(
        "Thornfield Observer",
        options,
        Box::new(|_cc| Ok(Box::new(ObserverApp::default()))),
    )
}
