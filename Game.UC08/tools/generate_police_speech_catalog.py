"""Generate the read-only UC08 speech reference from a supported local installation.

No audio data is copied. Pass --check to compare existing files without writing.
"""
import argparse
import csv
import hashlib
import io
import json
from pathlib import Path
import re
import struct
import sys

EXE_SHA = "6caed72ed53fd9603c8815d4f31e3de850a9b9e40848c91e7200e0e898af95b4"
FIRST = 0xD68CC8
END = 0xD69458
STEP = 8
LOCALES = ("ru", "en")
ROOT = Path(__file__).resolve().parents[2]


def require(condition, message):
    if not condition:
        raise ValueError(message)


def read_events(exe, evidence, assets):
    image = exe.read_bytes()
    require(hashlib.sha256(image).hexdigest() == EXE_SHA, "Unsupported nfs.exe")
    pe = struct.unpack_from("<I", image, 0x3C)[0]
    sections, = struct.unpack_from("<H", image, pe + 6)
    optional_size, = struct.unpack_from("<H", image, pe + 20)
    image_base, = struct.unpack_from("<I", image, pe + 52)
    require(image_base == 0x400000, "Unexpected preferred image base")
    layout = [
        struct.unpack_from("<4I", image, pe + 24 + optional_size + i * 40 + 8)
        for i in range(sections)
    ]

    def offset(va, size):
        for _, rva, raw_size, file_offset in layout:
            delta = va - image_base - rva
            if 0 <= delta and delta + size <= raw_size:
                return file_offset + delta
        raise ValueError(f"Unmapped executable address: {va:#x}")

    source = json.loads(evidence.read_text(encoding="utf-8"))
    require(len(source) == (END - FIRST) // STEP, "Incomplete descriptor table")
    events = []
    for va, entry in zip(range(FIRST, END, STEP), source):
        raw = image[offset(va, STEP):offset(va, STEP) + STEP]
        name_va, word = struct.unpack("<II", raw)
        name_pos = offset(name_va, 64)
        name = image[name_pos:name_pos + 64].split(b"\0", 1)[0].decode("ascii")
        require(re.fullmatch(r"[A-Za-z_][A-Za-z_0-9]*", name), f"Invalid identifier: {name}")
        require(
            (entry["descriptor_va"], entry["name_va"], entry["name"], entry["second_word"])
            == (va, name_va, name, word)
            and bytes.fromhex(entry["bytes"]) == raw,
            f"Descriptor mismatch: {va:#x}",
        )
        events.append((name, va))
    names = [name for name, _ in events]
    require(len(set(names)) == len(names), "Duplicate event name")
    name_table = ("\0".join(names) + "\0").encode("ascii")
    for lang in LOCALES:
        evt = (assets / f"copspeech_{lang}.evt").read_bytes()
        count, = struct.unpack_from("<H", evt, 16)
        require(count == len(names) and evt.endswith(name_table), f"{lang}: different EVT event table")
    return events


def read_big(path, extension, payload=False):
    """Read only the BIG4 directory unless the caller needs small header records."""
    with path.open("rb") as stream:
        magic, _, count, start = struct.unpack(">4sIII", stream.read(16))
        file_size = stream.seek(0, 2)
        require(magic == b"BIG4" and 16 <= start <= file_size and count <= (start - 16) // 10, path.name)
        stream.seek(16)
        directory = stream.read(start - 16)
        pos = 0
        result = {}
        for _ in range(count):
            offset, length = struct.unpack_from(">II", directory, pos)
            end = directory.index(b"\0", pos + 8)
            name, ext = directory[pos + 8:end].decode("ascii").rsplit(".", 1)
            require(ext == extension, f"Unexpected member extension: {ext}")
            require(name not in result and start <= offset <= file_size - length, f"Bad member: {name}")
            pos = end + 1
            if payload:
                stream.seek(offset)
            result[name] = (offset, length, stream.read(length) if payload else b"")
        return result


def make_banks(assets, events):
    event_names = {name for name, _ in events}
    report = io.StringIO(newline="")
    writer = csv.writer(report, delimiter="\t", lineterminator="\n")
    writer.writerow(("locale", "bank_member", "event_name_match", "header_group_hex",
                     "sample_count", "dat_offset_hex", "dat_size"))
    for lang in LOCALES:
        hdr, sth, dat = (
            read_big(assets / f"copspeech{ext}_{lang}.big", ext, payload=ext == "hdr")
            for ext in ("hdr", "sth", "dat")
        )
        require(hdr.keys() == sth.keys() == dat.keys(), f"{lang}: archive member sets differ")
        stats = {"banks": len(hdr), "samples": 0, "exact": 0, "prefixed": 0, "other": 0}
        for name in sorted(hdr):
            raw = hdr[name][2]
            group, = struct.unpack_from("<H", raw)
            sth_size = sth[name][1]
            require(sth_size and sth_size % 12 == 0, f"{lang}: unexpected sample records in {name}")
            samples = sth_size // 12
            require(samples == raw[3], f"{lang}: header/sample count mismatch in {name}")
            offset, size, _ = dat[name]
            stem = name.split("\\", 1)[0]
            if stem in event_names:
                event = stem
                stats["exact"] += 1
            elif stem.startswith("09") and stem[2:] in event_names:
                event = stem[2:]
                stats["prefixed"] += 1
            else:
                event = ""
                stats["other"] += 1
            stats["samples"] += samples
            writer.writerow((lang, name, event, f"{group:04X}", samples, f"{offset:08X}", size))
        print(f"{lang}: {stats}")
    return report.getvalue()


def make_header(events):
    event_ids = "\n".join(f"    {name}," for name, _ in events)
    table = "\n".join(f'    {{"{name}", 0x{va:08X}}},' for name, va in events)
    return f"""#pragma once

// Generated by Game.UC08/tools/generate_police_speech_catalog.py. Do not edit by hand.
// Read-only reference: no playback, hooks, game state changes or audio assets.
// Source: supported UC08 nfs.exe ({EXE_SHA})
// and both installed copspeech_*.evt event-name tables.

#include <array>
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace NFSMODSDK::UC08
{{
/// An authored speech event. These values index this catalog, not the native cue map.
enum class PoliceSpeechEvent : std::uint16_t
{{
{event_ids}
    Count
}};

/// A stock event name and preferred descriptor address for the verified UC08 executable.
struct PoliceSpeechEventInfo
{{
    std::string_view name;
    std::uintptr_t descriptorVa;
}};

inline constexpr std::array<PoliceSpeechEventInfo, static_cast<std::size_t>(PoliceSpeechEvent::Count)>
    PoliceSpeechEvents{{{{
{table}
}}}};

/// Read a catalog entry; null for an invalid identifier. Does not access the executable.
constexpr const PoliceSpeechEventInfo* GetPoliceSpeechEvent(PoliceSpeechEvent event) noexcept
{{
    const auto index = static_cast<std::size_t>(event);
    return index < PoliceSpeechEvents.size() ? &PoliceSpeechEvents[index] : nullptr;
}}

/// Exact, case-sensitive lookup. Returns Count for an unknown name.
constexpr PoliceSpeechEvent FindPoliceSpeechEvent(std::string_view name) noexcept
{{
    for (std::size_t index = 0; index < PoliceSpeechEvents.size(); ++index)
    {{
        if (PoliceSpeechEvents[index].name == name)
            return static_cast<PoliceSpeechEvent>(index);
    }}
    return PoliceSpeechEvent::Count;
}}

static_assert(PoliceSpeechEvents.size() == {len(events)});
static_assert(FindPoliceSpeechEvent("CallForRB_sub") == PoliceSpeechEvent::CallForRB_sub);
static_assert(GetPoliceSpeechEvent(PoliceSpeechEvent::CallForRB_sub)->descriptorVa == 0x00D69408);
static_assert(FindPoliceSpeechEvent("not a stock event") == PoliceSpeechEvent::Count);
static_assert(!GetPoliceSpeechEvent(PoliceSpeechEvent::Count));
}} // namespace NFSMODSDK::UC08
"""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game-dir", type=Path, required=True)
    parser.add_argument("--evidence", type=Path, required=True, help="speech-events.json from the UC08 static capture")
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    assets = args.game_dir / "SOUND" / "SPEECH"
    events = read_events(args.game_dir / "nfs.exe", args.evidence, assets)
    outputs = {
        ROOT / "Game.UC08/include/NFSMODSDK/Game.UC08/Audio/PoliceSpeechCatalog.h": make_header(events),
        ROOT / "Game.UC08/docs/police-speech-banks.tsv": make_banks(assets, events),
    }
    for path, content in outputs.items():
        if args.check:
            require(path.read_text(encoding="utf-8") == content, f"Generated file differs: {path.name}")
        else:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(content.encode("utf-8"))
    print(f"{len(events)} descriptors verified against nfs.exe and both EVT files.")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, struct.error) as error:
        sys.exit(str(error))
