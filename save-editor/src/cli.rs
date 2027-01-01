//! CLI interface for `ff7-save-editor`.

use crate::library::{detect_kind, list_slots, load_slot, save_slot, thousands, ContainerKind};
use crate::save::{
    accessory_name, armor_name, find_preset, format_play_time, item_name, materia_name, weapon_name,
    SaveRegion, SaveSnapshotJson, CHARACTER_NAMES, MAX_INVENTORY, MAX_MATERIA, NUM_CHARACTERS,
    STAT_NAMES, WARP_PRESETS,
};
use anyhow::{anyhow, bail, Context, Result};
use clap::{Parser, Subcommand};
use std::fs;
use std::path::PathBuf;

#[derive(Parser, Debug)]
#[command(
    name = "ff7-save-editor",
    version,
    about = "Final Fantasy VII Save Editor (ff7-pc card folders, PS1 .mcr/.mcd/.gme/.srm, FF7 PC/Steam save*.ff7)"
)]
pub struct Cli {
    /// Optional save file, PS1 memory card, or ff7-pc card folder to open in GUI mode
    pub path: Option<PathBuf>,

    #[command(subcommand)]
    pub command: Option<Command>,
}

#[derive(Subcommand, Debug)]
pub enum Command {
    /// Inspect a memory card, card folder, PC .ff7 file, or single save
    Inspect {
        path: PathBuf,
        #[arg(long)]
        slot: Option<u8>,
    },
    /// Edit fields on a save and write updated output (recalculates FF7 CRC16)
    Edit {
        path: PathBuf,
        #[arg(long)]
        slot: Option<u8>,
        #[arg(long)]
        out: Option<PathBuf>,
        #[arg(long)]
        gil: Option<u32>,
        #[arg(long)]
        gp: Option<u16>,
        #[arg(long)]
        play_seconds: Option<u32>,
        #[arg(long)]
        disc: Option<u8>,
        #[arg(long)]
        plot: Option<u16>,
        #[arg(long)]
        heal: bool,
        #[arg(long)]
        max_party: bool,
        #[arg(long)]
        all_limits: bool,
        #[arg(long)]
        unlock_phs: bool,
        #[arg(long)]
        all_items: bool,
        #[arg(long)]
        all_materia: bool,
        #[arg(long)]
        master_materia: bool,
    },
    /// Warp a save to a curated field/world location preset (use `presets` to list)
    Warp {
        path: PathBuf,
        #[arg(long)]
        preset: String,
        #[arg(long)]
        slot: Option<u8>,
        #[arg(long)]
        out: Option<PathBuf>,
    },
    /// List all built-in location warp presets
    Presets,
    /// Convert a save between ff7-pc card folder, PS1 .mcr/.mcd, FF7 PC save*.ff7, and raw 0x10F4
    Convert {
        src: PathBuf,
        dst: PathBuf,
        #[arg(long)]
        slot: Option<u8>,
        #[arg(long, default_value_t = 0)]
        dst_slot: u8,
        /// Target format: card, mcr, pc, raw
        #[arg(long, default_value = "card")]
        format: String,
        /// Target PS1 region for card/mcr output: usa, pal, pal-fr, pal-de, pal-es, jp, jp-int
        #[arg(long, default_value = "usa")]
        region: String,
    },
    /// Export a save to JSON
    ExportJson {
        path: PathBuf,
        out: PathBuf,
        #[arg(long)]
        slot: Option<u8>,
    },
    /// Apply a JSON snapshot onto a base save and write output
    ImportJson {
        json: PathBuf,
        base: PathBuf,
        out: PathBuf,
        #[arg(long)]
        slot: Option<u8>,
    },
}

fn resolve_slot(path: &PathBuf, kind: ContainerKind, slot: Option<u8>) -> Result<u8> {
    if let Some(s) = slot {
        return Ok(s);
    }
    let slots = list_slots(path, kind)?;
    slots
        .first()
        .map(|s| s.slot)
        .ok_or_else(|| anyhow!("no FF7 saves found in {}", path.display()))
}

pub fn run_cli(cmd: Command) -> Result<()> {
    match cmd {
        Command::Presets => {
            println!("{:<20} {:<4} {:<6} {}", "PRESET", "DISC", "LOC", "DESCRIPTION");
            for p in WARP_PRESETS {
                println!("{:<20} {:<4} {:<6} {}", p.slug, p.disc, p.location_id, p.label);
            }
            Ok(())
        }
        Command::Inspect { path, slot } => {
            let kind = detect_kind(&path)?;
            let summaries = list_slots(&path, kind)?;
            if slot.is_none() && summaries.len() > 1 {
                println!("Container: {} ({:?})", path.display(), kind);
                println!("{:<6} {:<10} {:<14} {:<4} {:<12} {:<10} {}", "SLOT", "REGION", "LEADER", "LV", "GIL", "TIME", "PLACE");
                for s in &summaries {
                    println!(
                        "{:<6} {:<10} {:<14} {:<4} {:<12} {:<10} {}{}",
                        s.slot,
                        s.region.code(),
                        s.leader_name,
                        s.leader_level,
                        thousands(s.gil as u64),
                        format_play_time(s.play_seconds),
                        s.place_name,
                        if s.checksum_ok { "" } else { " [BAD CRC]" }
                    );
                }
                return Ok(());
            }
            let target_slot = resolve_slot(&path, kind, slot)?;
            let (save, region) = load_slot(&path, kind, target_slot)?;
            println!("File:      {} (slot {}, region {})", path.display(), target_slot, region.label());
            println!(
                "Checksum:  0x{:04X} (computed 0x{:04X}) {}",
                save.stored_checksum(),
                save.computed_checksum(),
                if save.checksum_valid() { "OK" } else { "INVALID" }
            );
            println!(
                "Location:  {} (module {}, loc {}, disc {}, plot {})",
                save.place_name(),
                save.current_module(),
                save.location_id(),
                save.disc(),
                save.plot_progression()
            );
            println!(
                "Gil:       {}   GP: {}   Time: {}",
                thousands(save.gil() as u64),
                save.gp(),
                format_play_time(save.play_seconds())
            );
            let party = save.party_ids();
            let party_names: Vec<String> = party
                .iter()
                .map(|&id| {
                    if (id as usize) < NUM_CHARACTERS {
                        save.char_name(id as usize)
                    } else {
                        "-".into()
                    }
                })
                .collect();
            println!("Party:     {}", party_names.join(" / "));
            println!("\nCharacters:");
            for i in 0..NUM_CHARACTERS {
                let (hp, hp_max, _) = save.char_hp(i);
                let (mp, mp_max, _) = save.char_mp(i);
                let st = save.char_stats(i);
                println!(
                    "  [{}] {:<10} Lv.{:<2} HP {}/{:<4} MP {}/{:<3} Wpn: {:<16} Arm: {:<15} Acc: {}",
                    i,
                    save.char_name(i),
                    save.char_level(i),
                    hp,
                    hp_max,
                    mp,
                    mp_max,
                    weapon_name(save.char_weapon(i)),
                    armor_name(save.char_armor(i)),
                    accessory_name(save.char_accessory(i))
                );
                let _ = (st, STAT_NAMES, CHARACTER_NAMES);
            }
            let inv_count = (0..MAX_INVENTORY).filter(|&i| save.inventory_slot(i).is_some()).count();
            let mat_count = (0..MAX_MATERIA).filter(|&i| save.materia_slot(i).is_some()).count();
            println!("\nInventory: {inv_count} / {MAX_INVENTORY} slots used");
            for i in 0..MAX_INVENTORY.min(12) {
                if let Some(s) = save.inventory_slot(i) {
                    println!("  [{i:3}] {:<22} x{}", item_name(s.id), s.qty);
                }
            }
            println!("Materia:   {mat_count} / {MAX_MATERIA} slots used");
            for i in 0..MAX_MATERIA.min(12) {
                if let Some(m) = save.materia_slot(i) {
                    println!("  [{i:3}] {:<22} AP {}", materia_name(m.id), thousands(m.ap as u64));
                }
            }
            Ok(())
        }
        Command::Edit {
            path,
            slot,
            out,
            gil,
            gp,
            play_seconds,
            disc,
            plot,
            heal,
            max_party,
            all_limits,
            unlock_phs,
            all_items,
            all_materia,
            master_materia,
        } => {
            let kind = detect_kind(&path)?;
            let target_slot = resolve_slot(&path, kind, slot)?;
            let (mut save, region) = load_slot(&path, kind, target_slot)?;
            if let Some(v) = gil {
                save.set_gil(v);
            }
            if let Some(v) = gp {
                save.set_gp(v);
            }
            if let Some(v) = play_seconds {
                save.set_play_seconds(v);
            }
            if let Some(v) = disc {
                save.set_disc(v);
            }
            if let Some(v) = plot {
                save.set_plot_progression(v);
            }
            if heal {
                save.heal_all();
            }
            if max_party {
                save.max_party();
            }
            if all_limits {
                save.unlock_all_limits();
            }
            if unlock_phs {
                save.unlock_all_phs();
            }
            if all_items {
                save.give_all_items(99);
            }
            if all_materia || master_materia {
                save.give_all_materia(master_materia);
            }
            let dst = out.unwrap_or_else(|| path.clone());
            let dst_kind = if dst == path { kind } else { detect_kind(&dst).unwrap_or(kind) };
            save_slot(&dst, dst_kind, target_slot, region, &mut save, dst == path)?;
            println!(
                "Saved {} (slot {}, CRC 0x{:04X})",
                dst.display(),
                target_slot,
                save.stored_checksum()
            );
            Ok(())
        }
        Command::Warp {
            path,
            preset,
            slot,
            out,
        } => {
            let p = find_preset(&preset).ok_or_else(|| anyhow!("unknown preset '{preset}' (run `presets` to list)"))?;
            let kind = detect_kind(&path)?;
            let target_slot = resolve_slot(&path, kind, slot)?;
            let (mut save, region) = load_slot(&path, kind, target_slot)?;
            save.apply_preset(p);
            let dst = out.unwrap_or_else(|| path.clone());
            let dst_kind = if dst == path { kind } else { detect_kind(&dst).unwrap_or(kind) };
            save_slot(&dst, dst_kind, target_slot, region, &mut save, dst == path)?;
            println!("Warped slot {} to {} ({})", target_slot, p.label, dst.display());
            Ok(())
        }
        Command::Convert {
            src,
            dst,
            slot,
            dst_slot,
            format,
            region,
        } => {
            let src_kind = detect_kind(&src)?;
            let src_slot = resolve_slot(&src, src_kind, slot)?;
            let (mut save, src_region) = load_slot(&src, src_kind, src_slot)?;
            let target_region = SaveRegion::from_code(&region).unwrap_or(src_region);
            let dst_kind = match format.to_ascii_lowercase().as_str() {
                "card" | "dir" => ContainerKind::CardDir,
                "mcr" | "mcd" | "ps1" | "mc" => ContainerKind::Ps1Mcr,
                "pc" | "ff7" | "steam" => ContainerKind::PcFf7,
                "raw" => ContainerKind::RawSave,
                other => bail!("unknown format '{other}' (expected: card, mcr, pc, raw)"),
            };
            save_slot(&dst, dst_kind, dst_slot, target_region, &mut save, false)?;
            println!(
                "Converted {} (slot {}) -> {} (slot {}, {:?}, {})",
                src.display(),
                src_slot,
                dst.display(),
                dst_slot,
                dst_kind,
                target_region.code()
            );
            Ok(())
        }
        Command::ExportJson { path, out, slot } => {
            let kind = detect_kind(&path)?;
            let target_slot = resolve_slot(&path, kind, slot)?;
            let (save, _) = load_slot(&path, kind, target_slot)?;
            let json = serde_json::to_string_pretty(&save.to_snapshot())?;
            fs::write(&out, json).with_context(|| format!("writing {}", out.display()))?;
            println!("Exported slot {} to {}", target_slot, out.display());
            Ok(())
        }
        Command::ImportJson { json, base, out, slot } => {
            let text = fs::read_to_string(&json).with_context(|| format!("reading {}", json.display()))?;
            let snap: SaveSnapshotJson = serde_json::from_str(&text)?;
            let kind = detect_kind(&base)?;
            let target_slot = resolve_slot(&base, kind, slot)?;
            let (mut save, region) = load_slot(&base, kind, target_slot)?;
            save.apply_snapshot(&snap);
            let dst_kind = detect_kind(&out).unwrap_or(kind);
            save_slot(&out, dst_kind, target_slot, region, &mut save, out == base)?;
            println!("Imported {} -> {} (slot {})", json.display(), out.display(), target_slot);
            Ok(())
        }
    }
}
