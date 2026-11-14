use crate::telemetry::{AgentInfo, TelemetryMap};
use crate::ui::agent_colors::agent_color;
use eframe::egui::{self, Color32, Pos2, Rect, Stroke, StrokeKind, Vec2};

pub fn render_world(
    ui: &mut egui::Ui,
    map: Option<&TelemetryMap>,
    agents: &[AgentInfo],
    selected_agent_id: Option<u32>,
){
    ui.heading("World Map");
    ui.separator();

    let Some(map) = map else {
        ui.label("Waiting for map telemetry...");
        return;
    };

    let w = map.world.width as usize;
    let h = map.world.height as usize;

    if w == 0 || h == 0 || map.tiles.len() != w.saturating_mul(h) {
        ui.label("Invalid map data");
        return;
    }

    let (viewport, _) = ui.allocate_exact_size(
        ui.available_size(),
        egui::Sense::hover(),
    );

    let painter = ui.painter_at(viewport);
    painter.rect_filled(viewport, 4.0, Color32::from_rgb(17, 24, 22));

    let size = ((viewport.width() - 24.0) / w as f32)
        .min((viewport.height() - 24.0) / h as f32)
        .max(0.1);

    let origin = viewport.center()
        - Vec2::new(w as f32 * size, h as f32 * size) * 0.5;

    // Terrain and crops.
    for (i, tile) in map.tiles.iter().enumerate() {
        let x = i % w;
        let y = i / w;

        let rect = tile_rect(origin, x as f32, y as f32, size);
        painter.rect_filled(rect, 0.0, terrain_color(&tile.r#type));

        if let Some(crop) = &tile.crop {
            let color = crop_color(crop);
            painter.circle_filled(
                rect.center(),
                size * 0.3,
                color,
            );
        }
    }

    // World objects.
    for (i, tile) in map.tiles.iter().enumerate() {
        let Some(object) = &tile.world_object else {
            continue;
        };

        if object.local_x != 0 || object.local_y != 0 {
            continue;
        }

        let rect = Rect::from_min_size(
            origin + Vec2::new((i % w) as f32 * size, (i / w) as f32 * size),
            Vec2::new(
                object.footprint_width as f32 * size,
                object.footprint_height as f32 * size,
            ),
        );

        draw_object(&painter, rect, &object.r#type, size);
    }

    // Agents
    for agent in agents {
        let pos = origin + Vec2::new(
            (agent.grid_x as f32 + 0.5) * size,
            (agent.grid_y as f32 + 0.5) * size,
        );

        let color = agent_color(agent.id);
        let radius = (size * 0.4).clamp(2.0, 6.0);
        let selected = selected_agent_id == Some(agent.id);

        painter.circle_stroke(
            pos,
            radius + 2.5,
            Stroke::new(
                if selected { 2.0 } else { 1.2 },
                color,
            ),
        );

        if selected {
            painter.circle_stroke(
                pos,
                radius + 4.5,
                Stroke::new(1.0, color.gamma_multiply(0.5)),
            );
        }

        painter.circle_filled(pos, radius + 1.0, Color32::BLACK);
        painter.circle_filled(pos, radius, color);
    }

    // Map information.
    painter.text(
        viewport.min + Vec2::new(12.0, 12.0),
        egui::Align2::LEFT_TOP,
        format!("FARM  {} × {}", w, h),
        egui::FontId::monospace(12.0),
        Color32::from_rgb(190, 220, 190),
    );
}

fn tile_rect(origin: Pos2, x: f32, y: f32, size: f32) -> Rect {
    Rect::from_min_size(
        origin + Vec2::new(x * size, y * size),
        Vec2::splat(size),
    )
}

fn terrain_color(kind: &str) -> Color32 {
    match kind.to_ascii_lowercase().as_str() {
        "grass" => Color32::from_rgb(59, 99, 70),
        "soil" => Color32::from_rgb(111, 80, 61),
        "water" => Color32::from_rgb(42, 97, 132),
        "stone" => Color32::from_rgb(100, 110, 108),
        "path" => Color32::from_rgb(144, 121, 88),
        _ => Color32::from_rgb(65, 78, 69),
    }
}

fn draw_object(painter: &egui::Painter, rect: Rect, kind: &str, size: f32) {
    let name = kind.to_ascii_lowercase();
    let center = rect.center();

    let color = if name.contains("house") {
        Color32::from_rgb(159, 82, 68)
    } else if name.contains("tree") {
        Color32::from_rgb(39, 126, 73)
    } else if name.contains("rock") {
        Color32::from_rgb(145, 151, 148)
    } else if name.contains("bridge") || name.contains("fence") {
        Color32::from_rgb(177, 138, 91)
    } else if name.contains("flower") {
        Color32::from_rgb(223, 117, 164)
    } else {
        Color32::from_rgb(207, 174, 111)
    };

    if name.contains("house") {
        painter.rect_filled(rect.shrink(1.0), 2.0, color);
        painter.rect_stroke(
            rect.shrink(1.0),
            2.0,
            Stroke::new(1.0, Color32::from_rgb(220, 157, 113)),
            StrokeKind::Inside,
        );
    } else if name.contains("bridge") || name.contains("fence") {
        painter.rect_filled(rect.shrink(1.0), 1.0, color);
    } else {
        painter.circle_filled(center, size * 0.38, color);
    }
}


fn crop_color(crop: &str) -> egui::Color32{
    match crop.to_ascii_lowercase().as_str() {
        "wheat" => Color32::from_rgb(212, 175, 55),
        "corn" => Color32::from_rgb(220, 210, 70),
        "potato" => Color32::from_rgb(181, 145, 101),
        "carrot" => Color32::from_rgb(230, 120, 40),
        _ => Color32::from_rgb(120, 120, 120),
    }
}