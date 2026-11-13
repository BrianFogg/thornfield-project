pub mod agent_colors;
pub mod agent_details;
pub mod agents;
pub mod event_log;
pub mod header;
pub mod world;

pub use agent_colors::agent_color;
pub use agent_details::render_agent_details;
pub use agents::render_agents;
pub use event_log::render_event_log;
pub use header::render_header;
pub use world::render_world;
