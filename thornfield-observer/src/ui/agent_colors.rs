use eframe::egui;

pub fn agent_color(agent_id: u32) -> egui::Color32 {
    const COLORS: [egui::Color32; 6] = [
        egui::Color32::from_rgb(72, 150, 255),  // Blue
        egui::Color32::from_rgb(76, 215, 130),  // Green
        egui::Color32::from_rgb(245, 196, 81),  // Yellow
        egui::Color32::from_rgb(182, 132, 247), // Purple
        egui::Color32::from_rgb(240, 120, 120), // Red
        egui::Color32::from_rgb(81, 212, 208),  // Cyan
    ];

    let index = (agent_id.saturating_sub(1) as usize) % COLORS.len();

    COLORS[index]
}
