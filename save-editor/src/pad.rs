//! Gamepad input thread using `gilrs` (mirrors `final-fantasy-x-pc/save-editor/src/pad.rs`).

use eframe::egui;
use gilrs::{Axis, Button, Event, EventType, Gilrs};
use std::sync::mpsc::{channel, Receiver};
use std::time::{Duration, Instant};

#[derive(Default, Clone, Copy)]
pub struct PadInput {
    pub up: bool,
    pub down: bool,
    pub left: bool,
    pub right: bool,
    pub confirm: bool,
    pub back: bool,
    pub page: i32,
    pub save: bool,
    pub undo: bool,
}

pub struct Pad(Receiver<PadInput>);

const FIRST_REPEAT: Duration = Duration::from_millis(350);
const REPEAT: Duration = Duration::from_millis(75);

fn map_button(button: Button) -> PadInput {
    let mut p = PadInput::default();
    match button {
        Button::DPadUp => p.up = true,
        Button::DPadDown => p.down = true,
        Button::DPadLeft => p.left = true,
        Button::DPadRight => p.right = true,
        Button::South => p.confirm = true,
        Button::East => p.back = true,
        Button::LeftTrigger => p.page = -1,
        Button::RightTrigger => p.page = 1,
        Button::West => p.undo = true,
        Button::Start => p.save = true,
        _ => {}
    }
    p
}

fn stick_dir(axis: Axis, value: f32) -> Option<Button> {
    match axis {
        Axis::LeftStickX if value < -0.6 => Some(Button::DPadLeft),
        Axis::LeftStickX if value > 0.6 => Some(Button::DPadRight),
        Axis::LeftStickY if value < -0.6 => Some(Button::DPadDown),
        Axis::LeftStickY if value > 0.6 => Some(Button::DPadUp),
        _ => None,
    }
}

fn is_dir(b: Button) -> bool {
    matches!(b, Button::DPadUp | Button::DPadDown | Button::DPadLeft | Button::DPadRight)
}

impl Pad {
    pub fn new(ctx: egui::Context) -> Self {
        let (tx, rx) = channel();
        std::thread::spawn(move || {
            let Ok(mut gilrs) = Gilrs::new() else {
                return;
            };
            let mut held: Option<(Button, Instant)> = None;
            loop {
                let wait = held.map_or(Duration::from_secs(3600), |(_, at)| {
                    at.saturating_duration_since(Instant::now())
                });
                let mut out = None;
                match gilrs.next_event_blocking(Some(wait.max(Duration::from_millis(1)))) {
                    Some(Event { event: EventType::ButtonPressed(b, _), .. }) => {
                        out = Some(b);
                        held = is_dir(b).then(|| (b, Instant::now() + FIRST_REPEAT)).or(held);
                    }
                    Some(Event { event: EventType::ButtonReleased(b, _), .. }) => {
                        held = held.filter(|h| h.0 != b);
                    }
                    Some(Event { event: EventType::AxisChanged(axis, value, _), .. })
                        if matches!(axis, Axis::LeftStickX | Axis::LeftStickY) =>
                    {
                        let now = stick_dir(axis, value);
                        if now.is_none() || held.map(|h| h.0) != now {
                            held = now.map(|b| (b, Instant::now() + FIRST_REPEAT));
                            out = now;
                        }
                    }
                    Some(Event { event: EventType::Disconnected, .. }) => held = None,
                    _ => {}
                }
                if let Some((b, at)) = held.filter(|h| h.1 <= Instant::now()) {
                    out = Some(b);
                    held = Some((b, at.max(Instant::now()) + REPEAT));
                }
                if let Some(b) = out {
                    if tx.send(map_button(b)).is_err() {
                        return;
                    }
                    ctx.request_repaint();
                }
            }
        });
        Self(rx)
    }

    pub fn poll(&self) -> PadInput {
        let mut combined = PadInput::default();
        while let Ok(p) = self.0.try_recv() {
            combined.up |= p.up;
            combined.down |= p.down;
            combined.left |= p.left;
            combined.right |= p.right;
            combined.confirm |= p.confirm;
            combined.back |= p.back;
            combined.page += p.page;
            combined.save |= p.save;
            combined.undo |= p.undo;
        }
        combined
    }
}
