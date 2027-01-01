//! Classic FF7-styled egui interface for `ff7-save-editor`.

use crate::library::{
    detect_kind, discover_sources, list_backups, list_slots, load_slot, restore_backup, save_slot,
    thousands, ContainerKind, DiscoveredSource, SlotSummary,
};
use crate::look::{
    self, badge, card, materia_color, paint_ff7_window, section_title, CYAN, GOLD, GREY, OK_GREEN,
    WARN, WHITE,
};
use crate::pad::Pad;
use crate::save::{
    accessory_name, armor_name, character_weapon_range, format_play_time, item_name, materia_info,
    materia_name, weapon_name, Ff7Save, InvSlot, MateriaSlot, SaveRegion, SaveSnapshotJson,
    ACCESSORY_NAMES, ARMOR_NAMES, CHARACTER_NAMES, CONSUMABLE_NAMES, MATERIA_LIST, MAX_INVENTORY,
    MAX_MATERIA, NUM_CHARACTERS, STAT_NAMES, WARP_PRESETS, WEAPON_NAMES,
};
use crate::words::{self, tr, LANGUAGES};
use anyhow::Result;
use eframe::egui::{self, vec2, Color32, Margin, RichText, Ui};
use std::path::PathBuf;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
enum Tab {
    Saves,
    Party,
    Items,
    Materia,
    Story,
    Window,
    Copy,
}

impl Tab {
    const ALL: [Tab; 7] = [
        Tab::Saves,
        Tab::Party,
        Tab::Items,
        Tab::Materia,
        Tab::Story,
        Tab::Window,
        Tab::Copy,
    ];

    fn title(self) -> &'static str {
        match self {
            Tab::Saves => "Saves",
            Tab::Party => "Party",
            Tab::Items => "Items",
            Tab::Materia => "Materia",
            Tab::Story => "Story & Map",
            Tab::Window => "Window & Config",
            Tab::Copy => "Copy to...",
        }
    }
}

struct ActiveTarget {
    path: PathBuf,
    kind: ContainerKind,
    slot: u8,
    region: SaveRegion,
}

struct App {
    tab: Tab,
    pad: Pad,
    sources: Vec<DiscoveredSource>,
    selected_source: Option<usize>,
    slots: Vec<SlotSummary>,
    active: Option<ActiveTarget>,
    save: Option<Ff7Save>,
    undo_stack: Vec<Ff7Save>,
    dirty: bool,
    status: String,
    status_is_err: bool,
    selected_char: usize,
    item_filter: String,
    add_item_id: u16,
    add_item_qty: u8,
    materia_filter: String,
    add_materia_id: u8,
    add_materia_ap: u32,
    selected_preset: usize,
    copy_format: ContainerKind,
    copy_region: SaveRegion,
    copy_slot: u8,
    backups: Vec<PathBuf>,
}

impl App {
    fn new(cc: &eframe::CreationContext<'_>, initial_path: Option<PathBuf>) -> Self {
        look::setup(&cc.egui_ctx);
        words::init_from_system();
        let pad = Pad::new(cc.egui_ctx.clone());
        let mut app = Self {
            tab: Tab::Saves,
            pad,
            sources: discover_sources(),
            selected_source: None,
            slots: Vec::new(),
            active: None,
            save: None,
            undo_stack: Vec::new(),
            dirty: false,
            status: String::new(),
            status_is_err: false,
            selected_char: 0,
            item_filter: String::new(),
            add_item_id: 0,
            add_item_qty: 10,
            materia_filter: String::new(),
            add_materia_id: 49, // Fire
            add_materia_ap: 0,
            selected_preset: 0,
            copy_format: ContainerKind::Ps1Mcr,
            copy_region: SaveRegion::Usa,
            copy_slot: 0,
            backups: list_backups(),
        };

        if let Some(path) = initial_path {
            app.open_path(path);
        } else if !app.sources.is_empty() {
            app.select_source(0);
        }
        app
    }

    fn set_ok(&mut self, msg: impl Into<String>) {
        self.status = msg.into();
        self.status_is_err = false;
    }

    fn set_err(&mut self, msg: impl Into<String>) {
        self.status = msg.into();
        self.status_is_err = true;
    }

    fn open_path(&mut self, path: PathBuf) {
        match detect_kind(&path) {
            Ok(kind) => {
                let label = path
                    .file_name()
                    .and_then(|n| n.to_str())
                    .unwrap_or("Opened")
                    .to_owned();
                if let Some(pos) = self.sources.iter().position(|s| s.path == path) {
                    self.select_source(pos);
                } else {
                    self.sources.insert(0, DiscoveredSource { label, path, kind });
                    self.select_source(0);
                }
            }
            Err(e) => self.set_err(format!("Cannot open: {e}")),
        }
    }

    fn select_source(&mut self, idx: usize) {
        self.selected_source = Some(idx);
        let src = &self.sources[idx];
        match list_slots(&src.path, src.kind) {
            Ok(slots) => {
                self.slots = slots;
                if let Some(first) = self.slots.first().cloned() {
                    let path = src.path.clone();
                    let kind = src.kind;
                    self.load_from(path, kind, first.slot);
                }
            }
            Err(e) => {
                self.slots.clear();
                self.set_err(format!("Failed reading slots: {e}"));
            }
        }
    }

    fn load_from(&mut self, path: PathBuf, kind: ContainerKind, slot: u8) {
        match load_slot(&path, kind, slot) {
            Ok((save, region)) => {
                self.active = Some(ActiveTarget { path, kind, slot, region });
                self.save = Some(save);
                self.undo_stack.clear();
                self.dirty = false;
                self.copy_region = region;
                self.set_ok(format!("Loaded slot {} ({})", slot + 1, region.code()));
            }
            Err(e) => self.set_err(format!("Failed loading slot {}: {e}", slot + 1)),
        }
    }

    fn push_undo(&mut self) {
        if let Some(cur) = &self.save {
            if self.undo_stack.last() != Some(cur) {
                self.undo_stack.push(cur.clone());
                if self.undo_stack.len() > 64 {
                    self.undo_stack.remove(0);
                }
            }
        }
    }

    fn undo(&mut self) {
        if let Some(prev) = self.undo_stack.pop() {
            self.save = Some(prev);
            self.dirty = true;
            self.set_ok("Undid last change");
        }
    }

    fn write_current(&mut self) {
        let Some(target) = &self.active else {
            self.set_err("No target file selected — use Copy to... to save a new file.");
            return;
        };
        let path = target.path.clone();
        let kind = target.kind;
        let slot = target.slot;
        let region = target.region;
        let res = {
            let Some(save) = &mut self.save else {
                return;
            };
            save_slot(&path, kind, slot, region, save, true).map(|()| save.stored_checksum())
        };
        match res {
            Ok(crc) => {
                self.dirty = false;
                self.backups = list_backups();
                if let Some(idx) = self.selected_source {
                    if let Ok(slots) = list_slots(&self.sources[idx].path, self.sources[idx].kind) {
                        self.slots = slots;
                    }
                }
                self.set_ok(format!("Saved slot {} (CRC 0x{:04X})", slot + 1, crc));
            }
            Err(e) => self.set_err(format!("Save failed: {e}")),
        }
    }

    fn handle_shortcuts(&mut self, ctx: &egui::Context) {
        let pad_in = self.pad.poll();
        let mut page_delta = pad_in.page;
        let mut want_save = pad_in.save;
        let mut want_undo = pad_in.undo;

        ctx.input(|i| {
            if i.key_pressed(egui::Key::Tab) {
                page_delta += if i.modifiers.shift { -1 } else { 1 };
            }
            if i.modifiers.command && i.key_pressed(egui::Key::S) {
                want_save = true;
            }
            if i.modifiers.command && i.key_pressed(egui::Key::Z) {
                want_undo = true;
            }
        });

        let dropped: Vec<PathBuf> = ctx.input(|i| {
            i.raw
                .dropped_files
                .iter()
                .filter_map(|f| f.path.clone())
                .collect()
        });
        if let Some(path) = dropped.into_iter().next() {
            self.open_path(path);
        }

        if page_delta != 0 {
            let cur = Tab::ALL.iter().position(|&t| t == self.tab).unwrap_or(0) as i32;
            let next = (cur + page_delta).rem_euclid(Tab::ALL.len() as i32) as usize;
            self.tab = Tab::ALL[next];
        }
        if want_undo {
            self.undo();
        }
        if want_save {
            self.write_current();
        }
    }

    fn window_colors(&self) -> [[u8; 3]; 4] {
        self.save
            .as_ref()
            .map(|s| s.menu_colors())
            .unwrap_or([[0, 0, 176], [0, 0, 128], [0, 0, 80], [0, 0, 32]])
    }

    fn draw_top_bar(&mut self, ui: &mut Ui) {
        ui.horizontal(|ui| {
            ui.spacing_mut().item_spacing.x = 6.0;
            for tab in Tab::ALL {
                let active = self.tab == tab;
                let btn = egui::Button::new(
                    RichText::new(tr(tab.title()))
                        .size(14.5)
                        .strong()
                        .color(if active { GOLD } else { WHITE }),
                )
                .fill(if active {
                    Color32::from_rgb(36, 56, 134)
                } else {
                    Color32::from_rgba_premultiplied(12, 16, 44, 150)
                })
                .stroke(egui::Stroke::new(
                    if active { 1.5_f32 } else { 1.0_f32 },
                    if active { GOLD } else { look::CARD_STROKE },
                ));
                if ui.add(btn).clicked() {
                    self.tab = tab;
                }
            }

            ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                let mut lang = words::language();
                egui::ComboBox::from_id_salt("lang_combo")
                    .selected_text(LANGUAGES[lang])
                    .width(96.0)
                    .show_ui(ui, |ui| {
                        for (i, &name) in LANGUAGES.iter().enumerate() {
                            if ui.selectable_value(&mut lang, i, name).clicked() {
                                words::set_language(lang);
                            }
                        }
                    });
                if ui
                    .add_enabled(!self.undo_stack.is_empty(), egui::Button::new(tr("Undo")))
                    .clicked()
                {
                    self.undo();
                }
                let save_color = if self.dirty { GOLD } else { OK_GREEN };
                if ui
                    .add_enabled(
                        self.save.is_some(),
                        egui::Button::new(RichText::new(tr("Save")).strong().color(save_color)),
                    )
                    .clicked()
                {
                    self.write_current();
                }
            });
        });

        ui.add_space(6.0);
        ui.separator();
        ui.add_space(4.0);

        ui.horizontal(|ui| {
            ui.spacing_mut().item_spacing.x = 8.0;
            if let Some(save) = &self.save {
                let lead = save.party_ids()[0] as usize;
                let name = if lead < NUM_CHARACTERS {
                    save.char_name(lead)
                } else {
                    "Cloud".into()
                };
                let lv = if lead < NUM_CHARACTERS { save.char_level(lead) } else { 1 };
                badge(ui, &format!("{name} Lv.{lv}"), GOLD);
                badge(ui, &format!("{} Gil", thousands(save.gil() as u64)), WHITE);
                badge(ui, &format_play_time(save.play_seconds()), CYAN);
                if !save.place_name().is_empty() {
                    badge(ui, &save.place_name(), WHITE);
                }
                if save.checksum_valid() {
                    badge(ui, tr("Checksum OK"), OK_GREEN);
                } else {
                    badge(ui, tr("Bad checksum"), WARN);
                }
                if self.dirty {
                    badge(ui, tr("Unsaved changes"), GOLD);
                }
            } else {
                ui.label(
                    RichText::new(tr("Drop a .mcr, .mcd, .ff7, or card folder onto this window."))
                        .size(13.5)
                        .color(GREY),
                );
            }

            if !self.status.is_empty() {
                ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                    ui.label(
                        RichText::new(&self.status)
                            .size(13.5)
                            .color(if self.status_is_err { WARN } else { OK_GREEN }),
                    );
                });
            }
        });
    }

    fn draw_saves_tab(&mut self, ui: &mut Ui) {
        card(ui, |ui| {
            ui.horizontal_wrapped(|ui| {
                if ui.button(tr("Open file...")).clicked() {
                    if let Some(path) = rfd::FileDialog::new()
                        .add_filter("FF7 Saves", &["mcr", "mcd", "srm", "mc", "gme", "ff7", "mcs"])
                        .pick_file()
                    {
                        self.open_path(path);
                    }
                }
                if ui.button(tr("Open folder...")).clicked() {
                    if let Some(path) = rfd::FileDialog::new().pick_folder() {
                        self.open_path(path);
                    }
                }
                if ui.button(tr("New blank save")).clicked() {
                    self.save = Some(Ff7Save::blank());
                    self.active = None;
                    self.dirty = true;
                    self.undo_stack.clear();
                    self.set_ok("Created blank FF7 save");
                }
                if ui.button(tr("Reload")).clicked() {
                    self.sources = discover_sources();
                    self.backups = list_backups();
                    if let Some(i) = self.selected_source {
                        if i < self.sources.len() {
                            self.select_source(i);
                        }
                    }
                }
            });
        });

        ui.add_space(10.0);

        let avail_w = ui.available_width();
        let col_w = ((avail_w - 12.0) * 0.5).max(260.0);
        ui.horizontal_top(|ui| {
            ui.allocate_ui_with_layout(vec2(col_w, 300.0), egui::Layout::top_down(egui::Align::LEFT), |ui| {
                card(ui, |ui| {
                    ui.set_min_width(col_w - 28.0);
                    ui.set_min_height(276.0);
                    section_title(ui, tr("Discovered cards & files"));
                    egui::ScrollArea::vertical()
                        .id_salt("sources_scroll")
                        .max_height(240.0)
                        .show(ui, |ui| {
                            let mut picked = None;
                            if self.sources.is_empty() {
                                ui.label(RichText::new(tr("No saves found in this source.")).color(GREY));
                            }
                            for (i, src) in self.sources.iter().enumerate() {
                                let sel = self.selected_source == Some(i);
                                let resp = ui
                                    .vertical(|ui| {
                                        let r = ui.selectable_label(
                                            sel,
                                            RichText::new(&src.label).strong().color(if sel { GOLD } else { WHITE }),
                                        );
                                        ui.label(
                                            RichText::new(src.path.display().to_string())
                                                .size(11.5)
                                                .color(GREY),
                                        );
                                        ui.add_space(4.0);
                                        r
                                    })
                                    .inner;
                                if resp.clicked() {
                                    picked = Some(i);
                                }
                            }
                            if let Some(i) = picked {
                                self.select_source(i);
                            }
                        });
                });
            });

            ui.add_space(12.0);

            ui.allocate_ui_with_layout(vec2(col_w, 300.0), egui::Layout::top_down(egui::Align::LEFT), |ui| {
                card(ui, |ui| {
                    ui.set_min_width(col_w - 28.0);
                    ui.set_min_height(276.0);
                    section_title(ui, tr("Slots in selected source"));
                    if self.slots.is_empty() {
                        ui.label(RichText::new(tr("No saves found in this source.")).color(GREY));
                    } else {
                        egui::ScrollArea::vertical()
                            .id_salt("slots_scroll")
                            .max_height(240.0)
                            .show(ui, |ui| {
                                let mut load_slot_idx = None;
                                for s in &self.slots {
                                    let is_active = self.active.as_ref().is_some_and(|a| a.slot == s.slot);
                                    let title = format!(
                                        "Slot {:02} [{}]  —  {} Lv.{}",
                                        s.slot + 1,
                                        s.region.code().to_uppercase(),
                                        s.leader_name,
                                        s.leader_level,
                                    );
                                    let sub = format!(
                                        "{} Gil  •  {}  •  {}",
                                        thousands(s.gil as u64),
                                        format_play_time(s.play_seconds),
                                        s.place_name
                                    );
                                    if ui
                                        .selectable_label(
                                            is_active,
                                            RichText::new(title).strong().color(if is_active { GOLD } else { WHITE }),
                                        )
                                        .clicked()
                                    {
                                        load_slot_idx = Some(s.slot);
                                    }
                                    ui.label(RichText::new(sub).size(12.0).color(GREY));
                                    ui.add_space(4.0);
                                }
                                if let (Some(slot), Some(src_idx)) = (load_slot_idx, self.selected_source) {
                                    let path = self.sources[src_idx].path.clone();
                                    let kind = self.sources[src_idx].kind;
                                    self.load_from(path, kind, slot);
                                }
                            });
                    }
                });
            });
        });

        ui.add_space(10.0);
        card(ui, |ui| {
            ui.set_min_width(avail_w - 28.0);
            section_title(ui, tr("Backups"));
            if self.backups.is_empty() {
                ui.label(RichText::new("—").color(GREY));
            } else {
                egui::ScrollArea::vertical()
                    .id_salt("backups_scroll")
                    .max_height(110.0)
                    .show(ui, |ui| {
                        let mut restore_req = None;
                        for bak in &self.backups {
                            ui.horizontal(|ui| {
                                let name = bak.file_name().and_then(|n| n.to_str()).unwrap_or("backup");
                                ui.label(RichText::new(name).size(13.0));
                                ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                                    if self.active.is_some() && ui.small_button(tr("Restore")).clicked() {
                                        restore_req = Some(bak.clone());
                                    }
                                });
                            });
                        }
                        if let (Some(bak), Some(target)) = (restore_req, self.active.as_ref()) {
                            let dst = if target.kind == ContainerKind::CardDir {
                                crate::card_dir::resolve_card_dir(&target.path)
                                    .join(target.region.slot_filename(target.slot))
                            } else {
                                target.path.clone()
                            };
                            match restore_backup(&bak, &dst) {
                                Ok(()) => {
                                    let p = target.path.clone();
                                    let k = target.kind;
                                    let s = target.slot;
                                    self.load_from(p, k, s);
                                    self.set_ok("Restored backup");
                                }
                                Err(e) => self.set_err(format!("Restore failed: {e}")),
                            }
                        }
                    });
            }
        });
    }

    fn draw_party_tab(&mut self, ui: &mut Ui) {
        if self.save.is_none() {
            card(ui, |ui| {
                ui.label(
                    RichText::new(tr("No save loaded. Pick a card on the Saves tab or drop a file here.")).color(GREY),
                );
            });
            return;
        }
        let mut changed = false;
        let mut snap_before = self.save.clone();

        // Top toolbar card: Quick Actions + Active Party
        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            ui.horizontal_wrapped(|ui| {
                ui.label(RichText::new(tr("Quick Actions")).strong().color(CYAN));
                if ui.button(tr("Heal All HP/MP")).clicked() {
                    self.save.as_mut().unwrap().heal_all();
                    changed = true;
                }
                if ui.button(tr("Max All Characters")).clicked() {
                    self.save.as_mut().unwrap().max_party();
                    changed = true;
                }
                if ui.button(tr("Unlock All Limits")).clicked() {
                    self.save.as_mut().unwrap().unlock_all_limits();
                    changed = true;
                }
                if ui.button(tr("Unlock All PHS")).clicked() {
                    self.save.as_mut().unwrap().unlock_all_phs();
                    changed = true;
                }
            });

            ui.add_space(6.0);
            let save = self.save.as_mut().unwrap();
            ui.horizontal(|ui| {
                ui.label(RichText::new(tr("Active Party (3 slots)")).strong().color(CYAN));
                let mut party = save.party_ids();
                let mut pchanged = false;
                for slot in 0..3 {
                    let current_label = if (party[slot] as usize) < NUM_CHARACTERS {
                        save.char_name(party[slot] as usize)
                    } else {
                        tr("Empty").to_owned()
                    };
                    egui::ComboBox::from_id_salt(format!("party_slot_{slot}"))
                        .selected_text(current_label)
                        .width(130.0)
                        .show_ui(ui, |ui| {
                            for id in 0..NUM_CHARACTERS as u8 {
                                if ui.selectable_value(&mut party[slot], id, CHARACTER_NAMES[id as usize]).changed() {
                                    pchanged = true;
                                }
                            }
                            if slot > 0 && ui.selectable_value(&mut party[slot], 0xFF, tr("Empty")).changed() {
                                pchanged = true;
                            }
                        });
                }
                if pchanged {
                    save.set_party_ids(party);
                    changed = true;
                }
            });
        });

        ui.add_space(10.0);

        let save = self.save.as_mut().unwrap();
        let avail_w = ui.available_width();
        let sidebar_w = 175.0;
        let detail_w = (avail_w - sidebar_w - 12.0).max(400.0);

        ui.horizontal_top(|ui| {
            // Left character selector list
            ui.allocate_ui_with_layout(vec2(sidebar_w, 420.0), egui::Layout::top_down(egui::Align::LEFT), |ui| {
                card(ui, |ui| {
                    ui.set_min_width(sidebar_w - 28.0);
                    section_title(ui, tr("Character"));
                    for i in 0..NUM_CHARACTERS {
                        let sel = self.selected_char == i;
                        let text = format!("{:<10} Lv.{:<2}", save.char_name(i), save.char_level(i));
                        if ui
                            .selectable_label(sel, RichText::new(text).color(if sel { GOLD } else { WHITE }))
                            .clicked()
                        {
                            self.selected_char = i;
                        }
                    }
                });
            });

            ui.add_space(12.0);

            // Right character details card
            ui.allocate_ui_with_layout(vec2(detail_w, 420.0), egui::Layout::top_down(egui::Align::LEFT), |ui| {
                card(ui, |ui| {
                    ui.set_min_width(detail_w - 28.0);
                    let ci = self.selected_char;
                    egui::ScrollArea::vertical().id_salt("party_scroll").show(ui, |ui| {
                        egui::Grid::new("char_grid")
                            .num_columns(2)
                            .spacing([20.0, 8.0])
                            .min_col_width(170.0)
                            .show(ui, |ui| {
                                ui.label(RichText::new(tr("Name")).color(CYAN));
                                let mut name = save.char_name(ci);
                                if ui.add(egui::TextEdit::singleline(&mut name).desired_width(180.0)).changed() {
                                    save.set_char_name(ci, &name);
                                    changed = true;
                                }
                                ui.end_row();

                                ui.label(RichText::new(tr("Level")).color(CYAN));
                                ui.horizontal(|ui| {
                                    let mut lv = save.char_level(ci);
                                    if ui.add(egui::DragValue::new(&mut lv).range(1..=99)).changed() {
                                        save.set_char_level(ci, lv);
                                        changed = true;
                                    }
                                    ui.add_space(16.0);
                                    ui.label(RichText::new(tr("EXP")).color(CYAN));
                                    let mut exp = save.char_exp(ci);
                                    if ui.add(egui::DragValue::new(&mut exp).range(0..=99_999_999u32)).changed() {
                                        save.set_char_exp(ci, exp);
                                        changed = true;
                                    }
                                });
                                ui.end_row();

                                ui.label(RichText::new(tr("HP (Current / Max / Base)")).color(CYAN));
                                let (mut hp_cur, mut hp_max, mut hp_base) = save.char_hp(ci);
                                ui.horizontal(|ui| {
                                    let c1 = ui.add(egui::DragValue::new(&mut hp_cur).range(0..=9999)).changed();
                                    ui.label("/");
                                    let c2 = ui.add(egui::DragValue::new(&mut hp_max).range(1..=9999)).changed();
                                    ui.label("/");
                                    let c3 = ui.add(egui::DragValue::new(&mut hp_base).range(1..=9999)).changed();
                                    if c1 || c2 || c3 {
                                        save.set_char_hp(ci, hp_cur, hp_max, hp_base);
                                        changed = true;
                                    }
                                });
                                ui.end_row();

                                ui.label(RichText::new(tr("MP (Current / Max / Base)")).color(CYAN));
                                let (mut mp_cur, mut mp_max, mut mp_base) = save.char_mp(ci);
                                ui.horizontal(|ui| {
                                    let c1 = ui.add(egui::DragValue::new(&mut mp_cur).range(0..=999)).changed();
                                    ui.label("/");
                                    let c2 = ui.add(egui::DragValue::new(&mut mp_max).range(0..=999)).changed();
                                    ui.label("/");
                                    let c3 = ui.add(egui::DragValue::new(&mut mp_base).range(0..=999)).changed();
                                    if c1 || c2 || c3 {
                                        save.set_char_mp(ci, mp_cur, mp_max, mp_base);
                                        changed = true;
                                    }
                                });
                                ui.end_row();

                                ui.label(RichText::new(tr("Weapon")).color(CYAN));
                                let mut wpn = save.char_weapon(ci);
                                let valid_wpns = character_weapon_range(ci);
                                egui::ComboBox::from_id_salt("char_weapon")
                                    .selected_text(format!("#{wpn} {}", weapon_name(wpn)))
                                    .width(250.0)
                                    .show_ui(ui, |ui| {
                                        for idx in valid_wpns {
                                            let wn = weapon_name(idx);
                                            if ui.selectable_value(&mut wpn, idx, format!("#{idx} {wn}")).changed() {
                                                save.set_char_weapon(ci, wpn);
                                                changed = true;
                                            }
                                        }
                                    });
                                ui.end_row();

                                ui.label(RichText::new(tr("Armor")).color(CYAN));
                                let mut arm = save.char_armor(ci);
                                egui::ComboBox::from_id_salt("char_armor")
                                    .selected_text(format!("#{arm} {}", armor_name(arm)))
                                    .width(250.0)
                                    .show_ui(ui, |ui| {
                                        for (idx, &an) in ARMOR_NAMES.iter().enumerate() {
                                            if ui.selectable_value(&mut arm, idx as u8, format!("#{idx} {an}")).changed() {
                                                save.set_char_armor(ci, arm);
                                                changed = true;
                                            }
                                        }
                                    });
                                ui.end_row();

                                ui.label(RichText::new(tr("Accessory")).color(CYAN));
                                let mut acc = save.char_accessory(ci);
                                egui::ComboBox::from_id_salt("char_acc")
                                    .selected_text(accessory_name(acc))
                                    .width(250.0)
                                    .show_ui(ui, |ui| {
                                        if ui.selectable_value(&mut acc, 0xFF, "(None)").changed() {
                                            save.set_char_accessory(ci, acc);
                                            changed = true;
                                        }
                                        for (idx, &an) in ACCESSORY_NAMES.iter().enumerate() {
                                            if ui.selectable_value(&mut acc, idx as u8, format!("#{idx} {an}")).changed() {
                                                save.set_char_accessory(ci, acc);
                                                changed = true;
                                            }
                                        }
                                    });
                                ui.end_row();

                                ui.label(RichText::new(tr("Row")).color(CYAN));
                                let mut back = save.char_back_row(ci);
                                ui.horizontal(|ui| {
                                    if ui.radio_value(&mut back, false, tr("Front")).changed() {
                                        save.set_char_back_row(ci, false);
                                        changed = true;
                                    }
                                    if ui.radio_value(&mut back, true, tr("Back")).changed() {
                                        save.set_char_back_row(ci, true);
                                        changed = true;
                                    }
                                    ui.add_space(16.0);
                                    ui.label(RichText::new(tr("Status")).color(CYAN));
                                    let mut st = save.char_status_flags(ci);
                                    if ui.radio_value(&mut st, 0, tr("Normal")).changed()
                                        || ui.radio_value(&mut st, 0x10, tr("Sadness")).changed()
                                        || ui.radio_value(&mut st, 0x20, tr("Fury")).changed()
                                    {
                                        save.set_char_status_flags(ci, st);
                                        changed = true;
                                    }
                                });
                                ui.end_row();

                                ui.label(RichText::new(tr("Limit Level")).color(CYAN));
                                let mut ll = save.char_limit_level(ci);
                                let mut lc = save.char_limit_charge(ci);
                                let mut kc = save.char_kill_count(ci);
                                ui.horizontal(|ui| {
                                    if ui.add(egui::DragValue::new(&mut ll).range(1..=4)).changed() {
                                        save.set_char_limit_level(ci, ll);
                                        changed = true;
                                    }
                                    ui.add_space(12.0);
                                    ui.label(RichText::new(tr("Limit Charge")).color(CYAN));
                                    if ui.add(egui::DragValue::new(&mut lc).range(0..=255)).changed() {
                                        save.set_char_limit_charge(ci, lc);
                                        changed = true;
                                    }
                                    ui.add_space(12.0);
                                    ui.label(RichText::new(tr("Kill Count")).color(CYAN));
                                    if ui.add(egui::DragValue::new(&mut kc).range(0..=65535)).changed() {
                                        save.set_char_kill_count(ci, kc);
                                        changed = true;
                                    }
                                });
                                ui.end_row();
                            });

                        ui.add_space(10.0);
                        ui.separator();
                        ui.add_space(6.0);

                        // Clean aligned 7-column table for Base Stats & Source Bonuses
                        let mut stats = save.char_stats(ci);
                        let mut bonuses = save.char_bonuses(ci);
                        let mut st_changed = false;
                        let mut bn_changed = false;
                        egui::Grid::new("stats_table")
                            .num_columns(7)
                            .spacing([14.0, 6.0])
                            .show(ui, |ui| {
                                ui.label("");
                                for &name in &STAT_NAMES {
                                    ui.label(RichText::new(name).strong().color(CYAN));
                                }
                                ui.end_row();

                                ui.label(RichText::new(tr("Base Stats")).color(WHITE));
                                for s in 0..6 {
                                    if ui.add(egui::DragValue::new(&mut stats[s]).range(0..=255)).changed() {
                                        st_changed = true;
                                    }
                                }
                                ui.end_row();

                                ui.label(RichText::new(tr("Source Bonuses")).color(WHITE));
                                for s in 0..6 {
                                    if ui.add(egui::DragValue::new(&mut bonuses[s]).range(0..=255)).changed() {
                                        bn_changed = true;
                                    }
                                }
                                ui.end_row();
                            });
                        if st_changed {
                            save.set_char_stats(ci, stats);
                            changed = true;
                        }
                        if bn_changed {
                            save.set_char_bonuses(ci, bonuses);
                            changed = true;
                        }
                    });
                });
            });
        });

        if changed {
            if let Some(prev) = snap_before.take() {
                self.undo_stack.push(prev);
            }
            self.dirty = true;
        }
    }

    fn draw_items_tab(&mut self, ui: &mut Ui) {
        if self.save.is_none() {
            card(ui, |ui| {
                ui.label(
                    RichText::new(tr("No save loaded. Pick a card on the Saves tab or drop a file here.")).color(GREY),
                );
            });
            return;
        }
        let mut changed = false;
        let snap_before = self.save.clone();
        let save = self.save.as_mut().unwrap();

        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            ui.horizontal_wrapped(|ui| {
                if ui.button(tr("All Consumables x99")).clicked() {
                    save.give_all_items(99);
                    changed = true;
                }
                ui.separator();
                ui.label(RichText::new(tr("Add item")).color(CYAN));
                egui::ComboBox::from_id_salt("add_item_combo")
                    .selected_text(item_name(self.add_item_id))
                    .width(200.0)
                    .show_ui(ui, |ui| {
                        for &(name, id) in CONSUMABLE_NAMES {
                            ui.selectable_value(&mut self.add_item_id, id, name);
                        }
                        for (idx, &name) in WEAPON_NAMES.iter().enumerate() {
                            ui.selectable_value(&mut self.add_item_id, 128 + idx as u16, format!("[W] {name}"));
                        }
                        for (idx, &name) in ARMOR_NAMES.iter().enumerate() {
                            ui.selectable_value(&mut self.add_item_id, 256 + idx as u16, format!("[A] {name}"));
                        }
                        for (idx, &name) in ACCESSORY_NAMES.iter().enumerate() {
                            ui.selectable_value(&mut self.add_item_id, 288 + idx as u16, format!("[Acc] {name}"));
                        }
                    });
                ui.add(egui::DragValue::new(&mut self.add_item_qty).range(1..=99).prefix("x"));
                if ui.button("+").clicked() {
                    if let Some(empty_idx) = (0..MAX_INVENTORY).find(|&i| save.inventory_slot(i).is_none()) {
                        save.set_inventory_slot(
                            empty_idx,
                            Some(InvSlot { id: self.add_item_id, qty: self.add_item_qty }),
                        );
                        changed = true;
                    }
                }
                ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                    ui.add(
                        egui::TextEdit::singleline(&mut self.item_filter)
                            .desired_width(180.0)
                            .hint_text(tr("Filter items...")),
                    );
                });
            });
        });

        ui.add_space(10.0);

        let filter = self.item_filter.to_ascii_lowercase();
        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            egui::ScrollArea::vertical().id_salt("items_scroll").show(ui, |ui| {
                egui::Grid::new("items_grid")
                    .num_columns(4)
                    .striped(true)
                    .spacing([18.0, 6.0])
                    .min_col_width(50.0)
                    .show(ui, |ui| {
                        for i in 0..MAX_INVENTORY {
                            let Some(mut slot) = save.inventory_slot(i) else {
                                continue;
                            };
                            let name = item_name(slot.id);
                            if !filter.is_empty() && !name.to_ascii_lowercase().contains(&filter) {
                                continue;
                            }
                            ui.label(RichText::new(format!("#{i:03}")).color(GREY));
                            ui.label(RichText::new(name).color(WHITE));
                            if ui.add(egui::DragValue::new(&mut slot.qty).range(1..=99).prefix("x")).changed() {
                                save.set_inventory_slot(i, Some(slot));
                                changed = true;
                            }
                            if ui.small_button(tr("Clear")).clicked() {
                                save.set_inventory_slot(i, None);
                                changed = true;
                            }
                            ui.end_row();
                        }
                    });
            });
        });

        if changed {
            if let Some(prev) = snap_before {
                self.undo_stack.push(prev);
            }
            self.dirty = true;
        }
    }

    fn draw_materia_tab(&mut self, ui: &mut Ui) {
        if self.save.is_none() {
            card(ui, |ui| {
                ui.label(
                    RichText::new(tr("No save loaded. Pick a card on the Saves tab or drop a file here.")).color(GREY),
                );
            });
            return;
        }
        let mut changed = false;
        let snap_before = self.save.clone();
        let save = self.save.as_mut().unwrap();

        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            ui.horizontal_wrapped(|ui| {
                if ui.button(tr("All Materia (Lv.1)")).clicked() {
                    save.give_all_materia(false);
                    changed = true;
                }
                if ui.button(tr("All Materia (Master)")).clicked() {
                    save.give_all_materia(true);
                    changed = true;
                }
                ui.separator();
                ui.label(RichText::new(tr("Add materia")).color(CYAN));
                egui::ComboBox::from_id_salt("add_mat_combo")
                    .selected_text(materia_name(self.add_materia_id))
                    .width(180.0)
                    .show_ui(ui, |ui| {
                        for m in MATERIA_LIST {
                            ui.selectable_value(&mut self.add_materia_id, m.id, m.name);
                        }
                    });
                ui.add(egui::DragValue::new(&mut self.add_materia_ap).range(0..=999_999u32).prefix("AP "));
                if ui.button("+").clicked() {
                    if let Some(empty_idx) = (0..MAX_MATERIA).find(|&i| save.materia_slot(i).is_none()) {
                        save.set_materia_slot(
                            empty_idx,
                            Some(MateriaSlot { id: self.add_materia_id, ap: self.add_materia_ap }),
                        );
                        changed = true;
                    }
                }
                ui.with_layout(egui::Layout::right_to_left(egui::Align::Center), |ui| {
                    ui.add(
                        egui::TextEdit::singleline(&mut self.materia_filter)
                            .desired_width(180.0)
                            .hint_text(tr("Filter materia...")),
                    );
                });
            });
        });

        ui.add_space(10.0);

        let filter = self.materia_filter.to_ascii_lowercase();
        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            egui::ScrollArea::vertical().id_salt("mat_scroll").show(ui, |ui| {
                egui::Grid::new("mat_grid")
                    .num_columns(5)
                    .striped(true)
                    .spacing([16.0, 6.0])
                    .show(ui, |ui| {
                        for i in 0..MAX_MATERIA {
                            let Some(mut m) = save.materia_slot(i) else {
                                continue;
                            };
                            let name = materia_name(m.id);
                            if !filter.is_empty() && !name.to_ascii_lowercase().contains(&filter) {
                                continue;
                            }
                            let info = materia_info(m.id);
                            let dot_color = info.map(|mi| materia_color(mi.kind)).unwrap_or(WHITE);
                            ui.label(RichText::new(format!("#{i:03}")).color(GREY));
                            ui.horizontal(|ui| {
                                ui.label(RichText::new("●").color(dot_color));
                                ui.label(RichText::new(name).color(WHITE));
                            });
                            if ui.add(egui::DragValue::new(&mut m.ap).range(0..=999_999u32).prefix("AP ")).changed() {
                                save.set_materia_slot(i, Some(m));
                                changed = true;
                            }
                            if let Some(mi) = info {
                                if mi.master_ap > 0 {
                                    if ui.small_button(tr("Master")).clicked() {
                                        m.ap = mi.master_ap;
                                        save.set_materia_slot(i, Some(m));
                                        changed = true;
                                    }
                                } else {
                                    ui.label("");
                                }
                            } else {
                                ui.label("");
                            }
                            if ui.small_button(tr("Clear")).clicked() {
                                save.set_materia_slot(i, None);
                                changed = true;
                            }
                            ui.end_row();
                        }
                    });
            });
        });

        if changed {
            if let Some(prev) = snap_before {
                self.undo_stack.push(prev);
            }
            self.dirty = true;
        }
    }

    fn draw_story_tab(&mut self, ui: &mut Ui) {
        if self.save.is_none() {
            card(ui, |ui| {
                ui.label(
                    RichText::new(tr("No save loaded. Pick a card on the Saves tab or drop a file here.")).color(GREY),
                );
            });
            return;
        }
        let mut changed = false;
        let snap_before = self.save.clone();
        let save = self.save.as_mut().unwrap();

        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            section_title(ui, tr("Story & Map"));
            egui::Grid::new("story_grid")
                .num_columns(2)
                .spacing([24.0, 10.0])
                .min_col_width(210.0)
                .show(ui, |ui| {
                    ui.label(RichText::new(tr("Gil")).color(CYAN));
                    let mut gil = save.gil();
                    if ui.add(egui::DragValue::new(&mut gil).range(0..=999_999_999u32)).changed() {
                        save.set_gil(gil);
                        changed = true;
                    }
                    ui.end_row();

                    ui.label(RichText::new(tr("Gold Saucer GP")).color(CYAN));
                    let mut gp = save.gp();
                    if ui.add(egui::DragValue::new(&mut gp).range(0..=10_000)).changed() {
                        save.set_gp(gp);
                        changed = true;
                    }
                    ui.end_row();

                    ui.label(RichText::new(tr("Play Time (seconds)")).color(CYAN));
                    let mut secs = save.play_seconds();
                    ui.horizontal(|ui| {
                        if ui.add(egui::DragValue::new(&mut secs).range(0..=359_999u32)).changed() {
                            save.set_play_seconds(secs);
                            changed = true;
                        }
                        ui.label(RichText::new(format_play_time(secs)).color(GREY));
                    });
                    ui.end_row();

                    ui.label(RichText::new(tr("Disc")).color(CYAN));
                    let mut disc = save.disc();
                    if ui.add(egui::DragValue::new(&mut disc).range(1..=3)).changed() {
                        save.set_disc(disc);
                        changed = true;
                    }
                    ui.end_row();

                    ui.label(RichText::new(tr("Plot Progression")).color(CYAN));
                    let mut plot = save.plot_progression();
                    if ui.add(egui::DragValue::new(&mut plot).range(0..=9999)).changed() {
                        save.set_plot_progression(plot);
                        changed = true;
                    }
                    ui.end_row();

                    ui.label(RichText::new(tr("Place Name")).color(CYAN));
                    let mut place = save.place_name();
                    if ui.add(egui::TextEdit::singleline(&mut place).desired_width(240.0)).changed() {
                        save.set_place_name(&place);
                        changed = true;
                    }
                    ui.end_row();

                    ui.label(RichText::new(tr("Module (1=Field, 3=World)")).color(CYAN));
                    let mut module = save.current_module();
                    if ui.add(egui::DragValue::new(&mut module).range(1..=10)).changed() {
                        save.set_current_module(module);
                        changed = true;
                    }
                    ui.end_row();

                    ui.label(RichText::new(tr("Location ID")).color(CYAN));
                    let mut loc = save.location_id();
                    if ui.add(egui::DragValue::new(&mut loc).range(0..=800)).changed() {
                        save.set_location_id(loc);
                        changed = true;
                    }
                    ui.end_row();
                });
        });

        ui.add_space(10.0);

        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            section_title(ui, tr("Warp Presets"));
            ui.horizontal(|ui| {
                egui::ComboBox::from_id_salt("warp_preset_combo")
                    .selected_text(WARP_PRESETS[self.selected_preset].label)
                    .width(380.0)
                    .show_ui(ui, |ui| {
                        for (i, p) in WARP_PRESETS.iter().enumerate() {
                            ui.selectable_value(&mut self.selected_preset, i, format!("{} (Disc {})", p.label, p.disc));
                        }
                    });
                if ui.button(tr("Apply Warp")).clicked() {
                    save.apply_preset(&WARP_PRESETS[self.selected_preset]);
                    changed = true;
                }
            });
        });

        if changed {
            if let Some(prev) = snap_before {
                self.undo_stack.push(prev);
            }
            self.dirty = true;
        }
    }

    fn draw_window_tab(&mut self, ui: &mut Ui) {
        if self.save.is_none() {
            card(ui, |ui| {
                ui.label(
                    RichText::new(tr("No save loaded. Pick a card on the Saves tab or drop a file here.")).color(GREY),
                );
            });
            return;
        }
        let mut changed = false;
        let snap_before = self.save.clone();
        let save = self.save.as_mut().unwrap();

        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            section_title(ui, tr("Window Gradient (4 Corners)"));
            let mut colors = save.menu_colors();
            let labels = ["Top-Left", "Top-Right", "Bottom-Left", "Bottom-Right"];
            ui.horizontal(|ui| {
                ui.spacing_mut().item_spacing.x = 20.0;
                for i in 0..4 {
                    ui.vertical(|ui| {
                        ui.label(RichText::new(tr(labels[i])).size(13.0).color(GREY));
                        if ui.color_edit_button_srgb(&mut colors[i]).changed() {
                            changed = true;
                        }
                    });
                }
                ui.add_space(12.0);
                if ui.button(tr("Reset Classic Blue")).clicked() {
                    colors = [[0, 0, 176], [0, 0, 128], [0, 0, 80], [0, 0, 32]];
                    changed = true;
                }
            });
            if changed {
                save.set_menu_colors(colors);
            }

            ui.add_space(12.0);
            let (preview_rect, _) = ui.allocate_exact_size(vec2(380.0, 96.0), egui::Sense::hover());
            paint_ff7_window(ui.painter(), preview_rect, colors, 1.0);
            ui.painter().text(
                preview_rect.center(),
                egui::Align2::CENTER_CENTER,
                "FINAL FANTASY VII",
                egui::FontId::proportional(20.0),
                Color32::WHITE,
            );
        });

        ui.add_space(10.0);

        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            egui::Grid::new("cfg_grid")
                .num_columns(2)
                .spacing([24.0, 10.0])
                .min_col_width(210.0)
                .show(ui, |ui| {
                    ui.label(RichText::new(tr("Battle Speed")).color(CYAN));
                    let mut bs = save.battle_speed();
                    if ui.add(egui::Slider::new(&mut bs, 0..=255)).changed() {
                        save.set_battle_speed(bs);
                        changed = true;
                    }
                    ui.end_row();

                    ui.label(RichText::new(tr("Battle Message Speed")).color(CYAN));
                    let mut bms = save.battle_msg_speed();
                    if ui.add(egui::Slider::new(&mut bms, 0..=255)).changed() {
                        save.set_battle_msg_speed(bms);
                        changed = true;
                    }
                    ui.end_row();

                    ui.label(RichText::new(tr("Field Message Speed")).color(CYAN));
                    let mut fms = save.field_msg_speed();
                    if ui.add(egui::Slider::new(&mut fms, 0..=255)).changed() {
                        save.set_field_msg_speed(fms);
                        changed = true;
                    }
                    ui.end_row();
                });
        });

        if changed {
            if let Some(prev) = snap_before {
                self.undo_stack.push(prev);
            }
            self.dirty = true;
        }
    }

    fn draw_copy_tab(&mut self, ui: &mut Ui) {
        if self.save.is_none() {
            card(ui, |ui| {
                ui.label(
                    RichText::new(tr("No save loaded. Pick a card on the Saves tab or drop a file here.")).color(GREY),
                );
            });
            return;
        }

        card(ui, |ui| {
            ui.set_min_width(ui.available_width());
            section_title(ui, tr("Copy active save to another format / card"));
            egui::Grid::new("copy_grid")
                .num_columns(2)
                .spacing([24.0, 10.0])
                .min_col_width(200.0)
                .show(ui, |ui| {
                    ui.label(RichText::new(tr("Target Format")).color(CYAN));
                    let fmt_label = match self.copy_format {
                        ContainerKind::CardDir => "FF7 PC Card Folder (bu00)",
                        ContainerKind::Ps1Mcr => "PS1 Memory Card (.mcr / .mcd)",
                        ContainerKind::PcFf7 => "FF7 PC / Steam (save00.ff7)",
                        ContainerKind::RawSave | ContainerKind::SingleBlock => "Raw SaveWork (4340 B)",
                    };
                    egui::ComboBox::from_id_salt("copy_fmt")
                        .selected_text(fmt_label)
                        .width(280.0)
                        .show_ui(ui, |ui| {
                            ui.selectable_value(&mut self.copy_format, ContainerKind::CardDir, "FF7 PC Card Folder (bu00)");
                            ui.selectable_value(&mut self.copy_format, ContainerKind::Ps1Mcr, "PS1 Memory Card (.mcr / .mcd)");
                            ui.selectable_value(&mut self.copy_format, ContainerKind::PcFf7, "FF7 PC / Steam (save00.ff7)");
                            ui.selectable_value(&mut self.copy_format, ContainerKind::RawSave, "Raw SaveWork (4340 B)");
                        });
                    ui.end_row();

                    ui.label(RichText::new(tr("Target Region")).color(CYAN));
                    egui::ComboBox::from_id_salt("copy_region")
                        .selected_text(self.copy_region.label())
                        .width(280.0)
                        .show_ui(ui, |ui| {
                            for r in SaveRegion::ALL {
                                ui.selectable_value(&mut self.copy_region, r, r.label());
                            }
                        });
                    ui.end_row();

                    ui.label(RichText::new(tr("Target Slot (1-15)")).color(CYAN));
                    let mut display_slot = self.copy_slot + 1;
                    if ui.add(egui::DragValue::new(&mut display_slot).range(1..=15)).changed() {
                        self.copy_slot = display_slot - 1;
                    }
                    ui.end_row();
                });

            ui.add_space(12.0);
            ui.horizontal(|ui| {
                if ui.button(tr("Export / Copy...")).clicked() {
                    let picked = match self.copy_format {
                        ContainerKind::CardDir => rfd::FileDialog::new().pick_folder(),
                        ContainerKind::Ps1Mcr => rfd::FileDialog::new().set_file_name("ff7_card.mcr").save_file(),
                        ContainerKind::PcFf7 => rfd::FileDialog::new().set_file_name("save00.ff7").save_file(),
                        ContainerKind::RawSave | ContainerKind::SingleBlock => {
                            rfd::FileDialog::new().set_file_name("ff7_save.bin").save_file()
                        }
                    };
                    if let Some(dst) = picked {
                        let mut clone = self.save.clone().unwrap();
                        match save_slot(&dst, self.copy_format, self.copy_slot, self.copy_region, &mut clone, false) {
                            Ok(()) => self.set_ok(format!("Exported to {}", dst.display())),
                            Err(e) => self.set_err(format!("Export failed: {e}")),
                        }
                    }
                }
                if ui.button(tr("Export JSON...")).clicked() {
                    if let Some(dst) = rfd::FileDialog::new().set_file_name("ff7_save.json").save_file() {
                        let snap = self.save.as_ref().unwrap().to_snapshot();
                        match serde_json::to_string_pretty(&snap).and_then(|s| Ok(std::fs::write(&dst, s))) {
                            Ok(Ok(())) => self.set_ok(format!("Exported JSON to {}", dst.display())),
                            Ok(Err(e)) => self.set_err(format!("Write failed: {e}")),
                            Err(e) => self.set_err(format!("JSON error: {e}")),
                        }
                    }
                }
                if ui.button(tr("Import JSON...")).clicked() {
                    if let Some(src) = rfd::FileDialog::new().add_filter("JSON", &["json"]).pick_file() {
                        match std::fs::read_to_string(&src)
                            .map_err(anyhow::Error::from)
                            .and_then(|s| Ok(serde_json::from_str::<SaveSnapshotJson>(&s)?))
                        {
                            Ok(snap) => {
                                self.push_undo();
                                self.save.as_mut().unwrap().apply_snapshot(&snap);
                                self.dirty = true;
                                self.set_ok(format!("Imported JSON from {}", src.display()));
                            }
                            Err(e) => self.set_err(format!("Import failed: {e}")),
                        }
                    }
                }
            });
        });
    }
}

impl eframe::App for App {
    fn update(&mut self, ctx: &egui::Context, _frame: &mut eframe::Frame) {
        self.handle_shortcuts(ctx);
        let colors = self.window_colors();

        egui::TopBottomPanel::top("top_bar")
            .frame(egui::Frame::new().fill(look::BG_DEEP).inner_margin(Margin {
                left: 12,
                right: 12,
                top: 12,
                bottom: 6,
            }))
            .show(ctx, |ui| {
                egui::Frame::new()
                    .fill(Color32::from_rgb(16, 24, 72))
                    .stroke(egui::Stroke::new(2.0_f32, look::BORDER_LIGHT))
                    .corner_radius(egui::CornerRadius::same(5))
                    .inner_margin(Margin::symmetric(14, 10))
                    .show(ui, |ui| {
                        self.draw_top_bar(ui);
                    });
            });

        egui::CentralPanel::default()
            .frame(egui::Frame::new().fill(look::BG_DEEP).inner_margin(Margin {
                left: 12,
                right: 12,
                top: 4,
                bottom: 12,
            }))
            .show(ctx, |ui| {
                let outer_rect = ui.available_rect_before_wrap();
                paint_ff7_window(ui.painter(), outer_rect, colors, 0.62);
                egui::Frame::new()
                    .inner_margin(Margin::same(16))
                    .show(ui, |ui| match self.tab {
                        Tab::Saves => self.draw_saves_tab(ui),
                        Tab::Party => self.draw_party_tab(ui),
                        Tab::Items => self.draw_items_tab(ui),
                        Tab::Materia => self.draw_materia_tab(ui),
                        Tab::Story => self.draw_story_tab(ui),
                        Tab::Window => self.draw_window_tab(ui),
                        Tab::Copy => self.draw_copy_tab(ui),
                    });
            });
    }
}

pub fn run_gui(initial_path: Option<PathBuf>) -> Result<()> {
    let options = eframe::NativeOptions {
        viewport: egui::ViewportBuilder::default()
            .with_inner_size([1040.0, 720.0])
            .with_min_inner_size([840.0, 580.0])
            .with_title("Final Fantasy VII — Save Editor"),
        ..Default::default()
    };
    eframe::run_native(
        "Final Fantasy VII — Save Editor",
        options,
        Box::new(move |cc| Ok(Box::new(App::new(cc, initial_path)))),
    )
    .map_err(|e| anyhow::anyhow!("eframe error: {e}"))
}
