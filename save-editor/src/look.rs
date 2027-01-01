//! Classic Final Fantasy VII window styling (4-corner gradient + silver bevel frame) for egui.

use crate::save::MateriaKind;
use eframe::egui::{self, epaint, pos2, vec2, Color32, CornerRadius, FontId, Margin, Rect, Stroke, StrokeKind, Ui};

pub const WHITE: Color32 = Color32::from_rgb(242, 245, 252);
pub const CYAN: Color32 = Color32::from_rgb(132, 224, 248);
pub const GOLD: Color32 = Color32::from_rgb(252, 208, 92);
pub const GREY: Color32 = Color32::from_rgb(166, 174, 196);
pub const WARN: Color32 = Color32::from_rgb(255, 128, 118);
pub const OK_GREEN: Color32 = Color32::from_rgb(112, 232, 156);
pub const BG_DEEP: Color32 = Color32::from_rgb(8, 10, 24);
pub const CARD_BG: Color32 = Color32::from_rgba_premultiplied(8, 10, 28, 175);
pub const CARD_STROKE: Color32 = Color32::from_rgb(92, 108, 152);
pub const BORDER_LIGHT: Color32 = Color32::from_rgb(224, 230, 244);
pub const BORDER_MID: Color32 = Color32::from_rgb(120, 134, 172);
pub const BORDER_DARK: Color32 = Color32::from_rgb(30, 36, 62);

pub fn setup(ctx: &egui::Context) {
    ctx.set_theme(egui::Theme::Dark);
    ctx.style_mut(|s| {
        let v = &mut s.visuals;
        v.panel_fill = BG_DEEP;
        v.window_fill = Color32::from_rgb(12, 16, 48);
        v.extreme_bg_color = Color32::from_rgb(10, 12, 30);
        v.override_text_color = Some(WHITE);
        v.selection.bg_fill = Color32::from_rgb(44, 88, 184);
        v.selection.stroke = Stroke::new(1.5_f32, GOLD);

        v.widgets.noninteractive.bg_fill = Color32::from_rgb(14, 18, 52);
        v.widgets.noninteractive.bg_stroke = Stroke::new(1.0_f32, CARD_STROKE);
        v.widgets.noninteractive.corner_radius = CornerRadius::same(4);

        v.widgets.inactive.bg_fill = Color32::from_rgb(24, 32, 82);
        v.widgets.inactive.weak_bg_fill = Color32::from_rgb(20, 28, 74);
        v.widgets.inactive.bg_stroke = Stroke::new(1.0_f32, BORDER_MID);
        v.widgets.inactive.corner_radius = CornerRadius::same(4);

        v.widgets.hovered.bg_fill = Color32::from_rgb(40, 58, 134);
        v.widgets.hovered.weak_bg_fill = Color32::from_rgb(36, 52, 124);
        v.widgets.hovered.bg_stroke = Stroke::new(1.5_f32, GOLD);
        v.widgets.hovered.corner_radius = CornerRadius::same(4);

        v.widgets.active.bg_fill = Color32::from_rgb(56, 82, 174);
        v.widgets.active.bg_stroke = Stroke::new(1.5_f32, WHITE);
        v.widgets.active.corner_radius = CornerRadius::same(4);

        s.spacing.item_spacing = vec2(10.0, 8.0);
        s.spacing.button_padding = vec2(12.0, 6.0);
        s.spacing.window_margin = Margin::same(14);
        s.spacing.interact_size = vec2(44.0, 28.0);
        s.spacing.combo_width = 200.0;
        s.spacing.slider_width = 220.0;
        s.spacing.scroll = egui::style::ScrollStyle::solid();
        s.spacing.scroll.bar_width = 10.0;
        s.override_font_id = Some(FontId::proportional(14.5));
    });
}

fn dim_corner(c: [u8; 3], scale: f32) -> Color32 {
    let f = |v: u8| ((v as f32 * scale).clamp(8.0, 255.0)) as u8;
    Color32::from_rgb(f(c[0]), f(c[1]), f(c[2]))
}

/// Paints an authentic FF7 4-corner gradient window with beveled silver border (matching `SysMenuDrawWindow`).
pub fn paint_ff7_window(painter: &egui::Painter, rect: Rect, corners: [[u8; 3]; 4], brightness: f32) {
    let mut mesh = epaint::Mesh::default();
    let tl = dim_corner(corners[0], brightness);
    let tr = dim_corner(corners[1], brightness);
    let bl = dim_corner(corners[2], brightness);
    let br = dim_corner(corners[3], brightness);
    let inner = rect.shrink(2.0);
    mesh.colored_vertex(pos2(inner.left(), inner.top()), tl);
    mesh.colored_vertex(pos2(inner.right(), inner.top()), tr);
    mesh.colored_vertex(pos2(inner.right(), inner.bottom()), br);
    mesh.colored_vertex(pos2(inner.left(), inner.bottom()), bl);
    mesh.add_triangle(0, 1, 2);
    mesh.add_triangle(0, 2, 3);
    painter.add(mesh);

    painter.rect_stroke(
        rect,
        CornerRadius::same(5),
        Stroke::new(2.0_f32, BORDER_LIGHT),
        StrokeKind::Inside,
    );
    painter.rect_stroke(
        rect.shrink(2.0),
        CornerRadius::same(3),
        Stroke::new(1.0_f32, BORDER_DARK),
        StrokeKind::Inside,
    );
}

/// Draws a clean inset card with consistent inner padding inside an FF7 window.
pub fn card(ui: &mut Ui, add_contents: impl FnOnce(&mut Ui)) {
    egui::Frame::new()
        .fill(CARD_BG)
        .stroke(Stroke::new(1.0_f32, CARD_STROKE))
        .corner_radius(CornerRadius::same(5))
        .inner_margin(Margin::symmetric(14, 12))
        .show(ui, add_contents);
}

/// Draws a section title in cyan with subtle bottom spacing.
pub fn section_title(ui: &mut Ui, title: &str) {
    ui.label(egui::RichText::new(title).size(15.5).strong().color(CYAN));
    ui.add_space(4.0);
}

/// Draws a compact status badge pill.
pub fn badge(ui: &mut Ui, text: &str, color: Color32) {
    egui::Frame::new()
        .fill(Color32::from_rgba_premultiplied(12, 16, 40, 210))
        .stroke(Stroke::new(1.0_f32, color.gamma_multiply(0.55)))
        .corner_radius(CornerRadius::same(4))
        .inner_margin(Margin::symmetric(8, 3))
        .show(ui, |ui| {
            ui.label(egui::RichText::new(text).size(13.0).strong().color(color));
        });
}

pub fn materia_color(kind: MateriaKind) -> Color32 {
    match kind {
        MateriaKind::Magic => Color32::from_rgb(80, 224, 114),
        MateriaKind::Support => Color32::from_rgb(92, 178, 255),
        MateriaKind::Command => Color32::from_rgb(248, 216, 72),
        MateriaKind::Independent => Color32::from_rgb(208, 114, 248),
        MateriaKind::Summon => Color32::from_rgb(248, 88, 88),
    }
}
