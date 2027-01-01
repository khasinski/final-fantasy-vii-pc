"""USA Disc 1 field data in FieldRenderData.bg1 packet order."""

import re
import struct
from dataclasses import dataclass, replace
from pathlib import Path

import numpy as np

ROOT = Path(__file__).resolve().parents[2]
DISC = "Final Fantasy VII (USA) (Disc 1)"
DEFAULT_CUE = ROOT.parent / "ff7-demos-decomp" / "disc" / DISC / (DISC + ".cue")
FIELD = 117
# Disc 1 fields with private HD edits.
FIELDS = dict(
    enumerate(
        (
            "md1stin",
            "md1_1",
            "md1_2",
            "nrthmk",
            "nmkin_1",
            "elevtr1",
            "nmkin_2",
            "nmkin_3",
            "nmkin_4",
            "nmkin_5",
        ),
        start=116,
    )
)
FIELDS.update({
    66: "fship_1",
    67: "fship_12",
    68: "fship_2",
    69: "fship_22",
    70: "fship_23",
    71: "fship_24",
    72: "fship_25",
    73: "fship_3",
    74: "fship_4",
    75: "fship_42",
    76: "fship_5",
    77: "hill",
    78: "zz1",
    79: "zz2",
    80: "zz3",
    81: "zz4",
    82: "zz5",
    83: "zz6",
    84: "zz7",
    85: "zz8",
    86: "sea",
    87: "sky",
    88: "q_1",
    89: "q_2",
    90: "q_3",
    91: "q_4",
    126: "southmk1",
    127: "southmk2",
    128: "smkin_1",
    129: "smkin_2",
    130: "smkin_3",
    131: "smkin_4",
    132: "smkin_5",
    133: "md8_1",
    134: "md8_2",
    135: "md8_3",
    136: "md8_4",
    137: "md8brdg",
    138: "cargoin",
    139: "tin_1",
    140: "tin_2",
    141: "tin_3",
    142: "tin_4",
    143: "rootmap",
    144: "mds7st1",
    145: "mds7st2",
    146: "mds7st3",
    147: "mds7st32",
    148: "mds7_w1",
    149: "mds7_w2",
    150: "mds7_w3",
    151: "mds7",
    152: "mds7_im",
    153: "7min1",
    154: "mds7pb_1",
    155: "mds7pb_2",
    156: "mds7plr1",
    157: "mds7plr2",
    158: "pillar_1",
    159: "pillar_2",
    160: "pillar_3",
    161: "tunnel_1",
    162: "tunnel_2",
    163: "tunnel_3",
    164: "4sbwy_1",
    165: "4sbwy_2",
    166: "4sbwy_3",
    167: "4sbwy_4",
    168: "4sbwy_5",
    169: "4sbwy_6",
    170: "mds5_5",
    171: "mds5_4",
    172: "mds5_3",
    173: "mds5_2",
    174: "5min1_1",
    175: "5min1_2",
    176: "mds5_dk",
    177: "mds5_1",
    178: "mds5_w",
    179: "mds5_i",
    180: "mds5_m",
    181: "church",
    182: "chrin_1a",
    183: "chrin_1b",
    184: "chrin_2",
    185: "chrin_3a",
    186: "chrin_3b",
    187: "eals_1",
    188: "ealin_1",
    189: "ealin_12",
    190: "ealin_2",
    191: "mds6_1",
    192: "mds6_2",
    193: "mds6_22",
    194: "mds6_3",
    195: "mrkt2",
    196: "mkt_w",
    197: "mkt_mens",
    198: "mkt_ia",
    199: "mktinn",
    200: "mkt_m",
    201: "mkt_s1",
    202: "mkt_s2",
    203: "mkt_s3",
    204: "mktpb",
    205: "mrkt1",
    206: "colne_1",
    207: "colne_2",
    208: "colne_3",
    209: "colne_4",
    210: "colne_5",
    211: "colne_6",
    212: "colne_b1",
    213: "colne_b3",
    214: "mrkt3",
    216: "onna_2",
    218: "onna_4",
    219: "onna_5",
    220: "onna_52",
    222: "mrkt4",
    223: "wcrimb_1",
    224: "wcrimb_2",
    225: "md0",
    226: "roadend",
    227: "sinbil_1",
    228: "sinbil_2",
    229: "blinst_1",
    230: "blinst_2",
    231: "blinst_3",
    232: "blinele",
    233: "eleout",
    234: "blin1",
    235: "blin2",
    236: "blin2_i",
    237: "blin3_1",
    238: "blin59",
    239: "blin60_1",
    240: "blin60_2",
    241: "blin61",
    242: "blin62_1",
    243: "blin62_2",
    244: "blin62_3",
    245: "blin63_1",
    246: "blin63_t",
    247: "blin64",
    248: "blin65_1",
    249: "blin65_2",
    250: "blin66_1",
    251: "blin66_2",
    252: "blin66_3",
    253: "blin66_4",
    254: "blin66_5",
    255: "blin66_6",
    256: "blin67_1",
    257: "blin671b",
    258: "blin67_2",
    259: "blin67_3",
    260: "blin673b",
    261: "blin67_4",
    262: "blin68_1",
    263: "blin68_2",
    264: "blin69_1",
    266: "blin70_1",
    267: "blin70_2",
    268: "blin70_3",
    269: "blin70_4",
    270: "niv_w",
    271: "nvmin1_1",
    272: "nvmin1_2",
    273: "nivinn_1",
    274: "nivinn_2",
    275: "nivinn_3",
    276: "niv_cl",
    277: "trackin",
    278: "trackin2",
    279: "nivgate",
    280: "nivgate2",
    281: "nivgate3",
    282: "nivl",
    283: "nivl_2",
    284: "nivl_3",
    285: "nivl_4",
    286: "niv_ti1",
    287: "niv_ti2",
    288: "niv_ti3",
    289: "niv_ti4",
    290: "nivl_b1",
    291: "nivl_b12",
    292: "nivl_b2",
    293: "nivl_b22",
    294: "nivl_e1",
    295: "nivl_e2",
    296: "nivl_e3",
    297: "sinin1_1",
    298: "sinin1_2",
    299: "sinin2_1",
    300: "sinin2_2",
    301: "sinin3",
    302: "sininb1",
    303: "sininb2",
    304: "sininb31",
    305: "sininb32",
    306: "sininb33",
    307: "sininb41",
    308: "sininb42",
    309: "sininb51",
    310: "sininb52",
    311: "mtnvl2",
    312: "mtnvl3",
    313: "mtnvl4",
    314: "mtnvl5",
    315: "mtnvl6",
    316: "mtnvl6b",
    317: "nvdun1",
    318: "nvdun2",
    319: "nvdun3",
    320: "nvdun31",
    321: "nvdun4",
    322: "nvmkin1",
    323: "nvmkin21",
    324: "nvmkin22",
    325: "nvmkin23",
    326: "nvmkin31",
    327: "nvmkin32",
    328: "elm_wa",
    329: "elm_i",
    330: "elmpb",
    331: "elminn_1",
    332: "elminn_2",
    333: "elmin1_1",
    334: "elmin1_2",
    335: "elm",
    336: "elmin2_1",
    337: "elmin2_2",
    338: "elmin3_1",
    339: "elmin3_2",
    340: "elmtow",
    341: "elmin4_1",
    342: "elmin4_2",
    343: "farm",
    344: "frmin",
    345: "frcyo",
    347: "fr_e",
    348: "sichi",
    349: "psdun_1",
    350: "psdun_2",
    351: "psdun_3",
    352: "psdun_4",
    353: "condor1",
    354: "condor2",
    355: "convil_1",
    356: "convil_2",
    358: "convil_4",
    359: "junon",
    360: "junonr1",
    361: "junonr2",
    362: "junonr3",
    363: "junonr4",
    364: "jun_wa",
    365: "jun_i1",
    366: "jun_m",
    367: "junmin1",
    368: "junmin2",
    369: "junmin3",
    370: "junonl1",
    371: "junonl2",
    372: "junonl3",
    373: "jun_w",
    374: "jun_a",
    375: "jun_i2",
    376: "juninn",
    377: "junpb_1",
    378: "junpb_2",
    379: "junpb_3",
    380: "junmin4",
    381: "junmin5",
    382: "jundoc1a",
    383: "jundoc1b",
    384: "junair",
    385: "junair2",
    386: "junin1",
    387: "junin1a",
    388: "junele1",
    389: "junin2",
    390: "junin3",
    391: "junele2",
    392: "junin4",
    393: "junin5",
    394: "junin6",
    395: "junin7",
    396: "junbin1",
    397: "junbin12",
    398: "junbin21",
    399: "junbin22",
    400: "junbin3",
    401: "junbin4",
    402: "junbin5",
    404: "junsbd1",
    405: "subin_1a",
    406: "subin_1b",
    407: "subin_2a",
    408: "subin_2b",
    409: "subin_3",
    411: "junone2",
    412: "junone3",
    413: "junone4",
    414: "junone5",
    415: "junone6",
    416: "junone7",
    417: "spgate",
    418: "spipe_1",
    419: "spipe_2",
    420: "semkin_1",
    421: "semkin_2",
    422: "semkin_8",
    423: "semkin_3",
    424: "semkin_4",
    425: "semkin_5",
    426: "semkin_6",
    427: "semkin_7",
    428: "ujunon1",
    429: "ujunon2",
    430: "ujunon3",
    431: "prisila",
    432: "ujun_w",
    433: "jumin",
    434: "ujunon4",
    435: "ujunon5",
    436: "ship_1",
    437: "ship_2",
    438: "shpin_22",
    439: "shpin_2",
    440: "shpin_3",
    441: "del1",
    442: "del12",
    443: "del2",
    444: "delinn",
    445: "delpb",
    446: "delmin1",
    447: "delmin12",
    448: "delmin2",
    449: "del3",
    450: "ncorel",
    451: "ncorel2",
    452: "ncorel3",
    453: "ncoin1",
    454: "ncoin2",
    455: "ncoin3",
    456: "ncoinn",
    457: "ropest",
    458: "mtcrl_0",
    459: "mtcrl_1",
    460: "mtcrl_2",
    461: "mtcrl_3",
    462: "mtcrl_4",
    463: "mtcrl_5",
    464: "mtcrl_6",
    465: "mtcrl_7",
    466: "mtcrl_8",
    467: "mtcrl_9",
    468: "corel1",
    469: "corel2",
    470: "corel3",
    471: "jail1",
    472: "jailin1",
    473: "jail2",
    474: "jailpb",
    475: "jailin2",
    476: "jailin3",
    477: "jailin4",
    478: "jail3",
    479: "jail4",
    480: "dyne",
    481: "desert1",
    482: "desert2",
    483: "corelin",
    484: "astage_a",
    485: "astage_b",
    486: "jet",
    487: "jetin1",
    488: "bigwheel",
    489: "bwhlin",
    490: "bwhlin2",
    491: "ghotel",
    492: "ghotin_1",
    493: "ghotin_4",
    494: "ghotin_2",
    495: "ghotin_3",
    496: "gldst",
    497: "gldgate",
    498: "gldinfo",
    499: "coloss",
    500: "coloin1",
    501: "coloin2",
    502: "clsin2_1",
    503: "clsin2_2",
    504: "clsin2_3",
    505: "games",
    506: "games_1",
    507: "games_2",
    508: "mogu_1",
    509: "chorace",
    510: "chorace2",
    511: "crcin_1",
    512: "crcin_2",
    513: "gldelev",
    514: "gonjun1",
    515: "gonjun2",
    516: "gnmkf",
    517: "gnmk",
    518: "gongaga",
    519: "gon_wa1",
    520: "gon_wa2",
    521: "gon_i",
    522: "gninn",
    523: "gomin",
    524: "goson",
    525: "cos_btm",
    526: "cos_btm2",
    527: "cosmo",
    528: "cosmo2",
    529: "cosin1",
    530: "cosin1_1",
    531: "cosin2",
    532: "cosin3",
    533: "cosin4",
    534: "cosin5",
    535: "cosmin2",
    536: "cosmin3",
    537: "cosmin4",
    538: "cosmin6",
    539: "cosmin7",
    540: "cos_top",
    541: "bugin1a",
    542: "bugin1b",
    543: "bugin1c",
    544: "bugin2",
    545: "bugin3",
    546: "gidun_1",
    547: "gidun_2",
    548: "gidun_4",
    549: "gidun_3",
    550: "seto1",
    551: "rckt2",
    552: "rckt3",
    553: "rkt_w",
    554: "rkt_i",
    555: "rktinn1",
    556: "rktinn2",
    557: "rckt",
    558: "rktsid",
    559: "rktmin1",
    560: "rktmin2",
    561: "rcktbas1",
    562: "rcktbas2",
    563: "rcktin1",
    564: "rcktin2",
    565: "rcktin3",
    566: "rcktin4",
    567: "rcktin5",
    568: "rcktin6",
    569: "rcktin7",
    570: "rcktin8",
    572: "yougan",
    573: "yougan2",
    574: "yougan3",
    575: "uta_wa",
    576: "uta_im",
    577: "utmin1",
    578: "utmin2",
    579: "uutai1",
    580: "utapb",
    581: "yufy1",
    582: "yufy2",
    583: "hideway1",
    584: "hideway2",
    585: "hideway3",
    586: "5tower",
    587: "uutai2",
    588: "uttmpin1",
    589: "uttmpin2",
    590: "uttmpin3",
    591: "uttmpin4",
    592: "datiao_1",
    593: "datiao_2",
    594: "datiao_3",
    595: "datiao_4",
    596: "datiao_5",
    597: "datiao_6",
    598: "datiao_7",
    599: "datiao_8",
    600: "jtempl",
    601: "jtemplb",
    602: "jtmpin1",
    603: "jtmpin2",
    604: "kuro_1",
    605: "kuro_2",
    606: "kuro_3",
    607: "kuro_4",
    608: "kuro_5",
    609: "kuro_6",
    610: "kuro_7",
    611: "kuro_8",
    612: "kuro_82",
    613: "kuro_9",
    614: "kuro_10",
    615: "kuro_11",
    616: "kuro_12",
    617: "bonevil",
    618: "slfrst_1",
    619: "slfrst_2",
    620: "anfrst_1",
    621: "anfrst_2",
    622: "anfrst_3",
    623: "anfrst_4",
    624: "anfrst_5",
    625: "sango1",
    626: "sango2",
    627: "sango3",
    628: "sandun_1",
    629: "sandun_2",
    630: "lost1",
    631: "losin1",
    632: "losin2",
    633: "losin3",
    634: "lost2",
    635: "lost3",
    636: "losinn",
    637: "loslake1",
    638: "loslake2",
    639: "loslake3",
    640: "blue_1",
    641: "blue_2",
    642: "white1",
    643: "white2",
    644: "hekiga",
    645: "whitein",
    646: "ancnt1",
    647: "ancnt2",
    648: "ancnt3",
    649: "ancnt4",
    650: "snw_w",
    651: "sninn_1",
    652: "sninn_2",
    653: "sninn_b1",
    654: "snow",
    655: "snmin1",
    656: "snmin2",
    657: "snmayor",
    658: "hyou1",
    659: "hyou2",
    660: "hyou3",
    661: "icedun_1",
    662: "icedun_2",
    663: "hyou4",
    664: "hyou5_1",
    665: "hyou5_2",
    666: "hyou5_3",
    667: "hyou5_4",
    668: "hyou6",
    669: "hyoumap",
    670: "move_s",
    671: "move_i",
    672: "move_f",
    673: "move_r",
    674: "move_u",
    675: "move_d",
    676: "hyou7",
    677: "hyou8_1",
    678: "hyou8_2",
    679: "hyou9",
    680: "hyou10",
    681: "hyou11",
    682: "hyou12",
    683: "hyou13_1",
    684: "hyou13_2",
    686: "gaiafoot",
    687: "holu_1",
    688: "holu_2",
    689: "gaia_1",
    690: "gaiin_1",
    691: "gaiin_2",
    692: "gaia_2",
    693: "gaiin_3",
    694: "gaia_31",
    695: "gaia_32",
    696: "gaiin_4",
    697: "gaiin_5",
    698: "gaiin_6",
    699: "gaiin_7",
    700: "crater_1",
    701: "crater_2",
    702: "trnad_1",
    703: "trnad_2",
    704: "trnad_3",
    705: "trnad_4",
    706: "trnad_51",
    707: "trnad_52",
    708: "trnad_53",
    709: "woa_1",
    710: "woa_2",
    711: "woa_3",
    712: "itown1a",
    713: "itown12",
    714: "itown1b",
    715: "itown2",
    716: "ithill",
    717: "itown_w",
    718: "itown_i",
    719: "itown_m",
    720: "ithos",
    721: "itmin1",
    722: "itmin2",
    723: "life",
    724: "life2",
    725: "zmind1",
    726: "zmind2",
    727: "zmind3",
    728: "zcoal_1",
    729: "zcoal_2",
    730: "zcoal_3",
    731: "md8_5",
    732: "md8_6",
    733: "md8_b1",
    734: "md8_b2",
    735: "4sbwy_22",
    736: "tunnel_4",
    737: "tunnel_5",
    738: "md8brdg2",
    739: "md8_32",
    740: "canon_1",
    741: "canon_2",
    742: "md_e1",
    744: "las0_1",
    745: "las0_2",
    746: "las0_3",
    747: "las0_4",
    748: "las0_5",
    749: "las0_6",
    750: "las0_7",
    751: "las0_8",
    752: "las1_1",
    753: "las1_2",
    754: "las1_3",
    755: "las1_4",
    756: "las2_1",
    757: "las2_2",
    758: "las2_3",
    759: "las2_4",
    760: "las3_1",
    761: "las3_2",
    762: "las3_3",
    763: "las4_0",
    764: "las4_1",
    765: "las4_2",
    766: "las4_3",
    767: "las4_4",
    768: "lastmap",
    771: "hill2",
    772: "bonevil2",
    773: "junone22",
    774: "rckt32",
    775: "jtemplc",
    777: "las4_42",
    778: "tunnel_6",
    779: "md8_52",
    780: "sininb34",
    781: "mds7st33",
    782: "midgal",
    783: "sininb35",
    784: "nivgate4",
    785: "sininb36",
    786: "ztruck",
})
TILE = 16


def bin_path(path):
    if path.suffix.lower() == ".bin":
        return path
    cue = path.read_text(encoding="utf-8-sig")
    match = re.search(
        r'FILE\s+"([^"]+)"\s+BINARY\s+TRACK\s+01\s+MODE2/2352\s+INDEX\s+01\s+00:00:00', cue, re.IGNORECASE
    )
    if not match:
        raise ValueError(f"{path}: expected a raw MODE2/2352 track starting at 00:00:00")
    return path.parent / match[1]


def expand(data):
    """FF7 LZS starts with the compressed size and a zeroed 4 KiB history."""
    if len(data) < 4 or struct.unpack_from("<I", data)[0] != len(data) - 4:
        raise ValueError("Invalid LZS length. Check the USA Disc 1 image and sector format.")
    out = bytearray()
    pos = 4
    while pos < len(data):
        flags = data[pos]
        pos += 1
        for bit in range(8):
            if pos == len(data):
                break
            if flags & (1 << bit):
                out.append(data[pos])
                pos += 1
            else:
                lo, hi = data[pos : pos + 2]
                pos += 2
                slot = lo | ((hi & 0xF0) << 4)
                # The ring cursor starts 18 bytes before slot zero.
                distance = (len(out) - 18 - slot) % 4096 or 4096
                for _ in range((hi & 15) + 3):
                    out.append(out[-distance] if distance <= len(out) else 0)
    return out


def read_field(disc, name):
    # Use the same raw sector positions as g_FieldFileInfo.
    table = ROOT / "include/versions/USA/retail_files.h"
    header = (table if table.is_file() else ROOT / "include/retail_files.h").read_text()

    def raw(field, kind):
        label = f"FIELD_{field}_{kind}"
        lba, size = (
            int(re.search(rf"^#define {prefix}_{label} (\d+)", header, re.MULTILINE)[1])
            for prefix in ("LBA", "SIZE")
        )
        disc.seek(lba * 2352)
        data = b"".join(disc.read(2352)[24:2072] for _ in range((size + 2047) // 2048))
        return data[:size]

    dat = expand(raw(name, "DAT"))
    mim = raw(name, "MIM")
    if name == "TUNNEL_6" and mim[32 * 2048 : 38 * 2048] == bytes(6 * 2048):
        # Six sectors are blank on USA Disc 1. The MIM on USA Discs 2
        # and 3 matches TUNNEL_4 byte for byte. Only use the Disc 1 twin
        # with identical packets and identical remaining compressed data.
        twin = raw("TUNNEL_4", "MIM")
        if (mim[:32 * 2048] != twin[:32 * 2048] or mim[38 * 2048:] != twin[38 * 2048:]
                or packets(dat) != packets(expand(raw("TUNNEL_4", "DAT")))):
            raise ValueError("Unexpected TUNNEL_6 data outside missing sectors")
        mim = twin
    return dat, expand(mim)


def load_vram(mim):
    """FieldLoadMimToVram uses word coordinates, with two 8-bit texels per word."""
    vram = bytearray(2048 * 512)
    offset = 0
    for block in range(3):
        if block == 2 and struct.unpack_from("<I", mim, offset)[0] == 0:
            break
        size, x, y, w, h = struct.unpack_from("<I4H", mim, offset)
        if not block:
            # LoadImage always uploads 16 rows, even for shorter palette blocks.
            x, y, w, h = 0, 480, 256, 16
        if x + w > 1024 or y + h > 512 or offset + 12 + w * h * 2 > len(mim):
            raise ValueError("Invalid MIM upload rectangle")
        for row in range(h):
            src = offset + 12 + row * w * 2
            dst = (y + row) * 2048 + x * 2
            vram[dst : dst + w * 2] = mim[src : src + w * 2]
        offset += size
    return vram


@dataclass(frozen=True)
class Tile:
    x: int
    y: int
    u: int
    v: int
    clut: int
    page: int
    depth: int = 4095
    parameter: int = 0
    state: int = 0


def packets(dat):
    """Mirror FieldBackgroundInitPackets: bg1[] contains layers 0 and 1 only."""
    scripts, _, tilemap, camera = struct.unpack_from("<4I", dat)
    base = scripts - 28  # seven PS1 addresses precede the scripts
    data = dat[tilemap - base : camera - base]
    layer0, pages, layer1, end = struct.unpack_from("<4I", data)
    page_start = pages
    record = 16
    tiles = []
    for layer, offset in enumerate((layer0, layer1)):
        while True:
            (y,) = struct.unpack_from("<h", data, record)
            record += 2
            if y == 0x7FFF:
                break
            first, count = struct.unpack_from("<HH", data, record)
            record += 4
            if layer == 0 and y == 0x7FFE:
                # addPrim prepends. This draw mode executes BEFORE the preceding
                # group of sprites, all read using the current page below.
                pages += 2
                continue
            if first != len(tiles):
                raise ValueError(f"Unexpected bg1 index {first}, expected {len(tiles)}")
            for _ in range(count):
                if layer == 0:
                    (page,) = struct.unpack_from("<H", data, pages)
                    tiles.append(Tile(*struct.unpack_from("<hhBBH", data, offset), page))
                    offset += 8
                else:
                    tiles.append(Tile(*struct.unpack_from("<hhBBHHHBB", data, offset)))
                    offset += 14
        if offset != (end if layer else page_start):
            raise ValueError(f"Unexpected layer {layer} size")
    return tiles


def decode_tiles(tiles, vram):
    """Retain the STP bit. 0x8000 is opaque black on a normal sprite."""
    words = np.frombuffer(vram, dtype="<u2").reshape(512, 1024)
    indices = words.view(np.uint8)
    result = np.empty((len(tiles), TILE, TILE), np.uint16)
    for i, t in enumerate(tiles):
        mode = (t.page >> 7) & 3
        if mode == 3 or t.u > 240 or t.v > 240:
            raise ValueError("Invalid or wrapping field tile")
        # A texture page starts at a multiple of 64 VRAM words. UVs count
        # texels, with 4, 2 or 1 texels per word depending on the page mode.
        x = (t.page & 15) * 64
        y = (t.page & 16) * 16 + t.v
        if mode == 2:
            result[i] = words[y : y + TILE, x + t.u : x + t.u + TILE]
            continue
        cx = (t.clut & 63) * 16
        palette = words[t.clut >> 6, cx : cx + (256 if mode else 16)]
        if mode:
            start = x * 2 + t.u
            pixels = indices[y : y + TILE, start : start + TILE]
        else:
            u = np.arange(t.u, t.u + TILE)
            packed = words[y : y + TILE, x + u // 4]
            pixels = (packed >> ((u % 4) * 4)) & 15
        result[i] = palette[pixels]
    return result


def rgb(words):
    values = np.stack([((words >> shift) & 31) for shift in (0, 5, 10)], axis=-1)
    return ((values << 3) | (values >> 2)).astype(np.uint8)


def extract(cue, field_id=FIELD):
    expected = FIELDS[field_id]
    with bin_path(cue).open("rb") as disc:
        dat, mim = read_field(disc, expected.upper())
    scripts, _, _, _, triggers = struct.unpack_from("<5I", dat)
    name = struct.unpack_from("<9s", dat, triggers - scripts + 28)[0].rstrip(b"\0")
    if name != expected.encode():
        raise ValueError(f"Unexpected field name {name!r} for {field_id}")
    tiles = packets(dat)
    # The elevator's actual packet extent is smaller than its camera limits.
    # Only the working canvas is translated. Atlas indices never change.
    x0 = min(t.x for t in tiles)
    y0 = min(t.y for t in tiles)
    tiles = [replace(t, x=t.x - x0, y=t.y - y0) for t in tiles]
    if field_id in (702, 704):
        # TRNAD_1/3 have a single isolated packet over 2,400 pixels
        # left of the scenery. Trim the empty gap on the authoring canvas,
        # leaving one blank tile as a guard. Keep every packet and index.
        left = min(t.x for t in tiles[1:])
        if tiles[0].x != 0 or left < 2400:
            raise ValueError("Unexpected Whirlwind Maze bounds")
        tiles[1:] = [replace(t, x=t.x - left + 2 * TILE) for t in tiles[1:]]
    return tiles, decode_tiles(tiles, load_vram(mim))


def region(t, scale=1):
    return np.s_[t.y * scale : (t.y + TILE) * scale, t.x * scale : (t.x + TILE) * scale]


@dataclass(frozen=True)
class Layer:
    parameter: int = 0
    state: int = 0
    blend: int = 0
    stack: int = 0

    @property
    def translucent(self):
        return bool(self.parameter & 128)


STATIC = Layer()


def contexts(tiles, words, field_id=None):
    """Split every phase by blend mode and per-pixel overlap, in draw order."""
    shape = max(t.y for t in tiles) + TILE, max(t.x for t in tiles) + TILE
    layers = {STATIC: np.zeros(shape, np.uint16)}
    owners = []
    # Smaller OT depth and, on ties, earlier packet win (addPrim prepends).
    for i in sorted(range(len(tiles)), key=lambda i: (tiles[i].depth, i)):
        t = tiles[i]
        key = Layer(t.parameter, t.state, (t.page >> 5) & 3 if t.parameter & 128 else 0)
        remaining = words[i] != 0
        while remaining.any():
            if key not in layers:
                layers[key] = np.zeros(shape, np.uint16)
            dst = layers[key][region(t)]
            mask = remaining & (dst == 0)
            if mask.any():
                dst[mask] = words[i][mask]
                owners.append((i, key, mask))
                remaining &= ~mask
            key = replace(key, stack=key.stack + 1)
    if not (layers[STATIC] & 0x7fff).any() or field_id in (702, 728, 730):
        # ELEOUT, TRNAD_1 and two train shots put the main scenery
        # on switches. Anchor the first opaque pose, back to front.
        # Do not replace static art behind a moving packet.
        background = layers[STATIC] != 0
        for i, key, mask in reversed(owners):
            if key.state == 1 and not key.translucent:
                area = region(tiles[i])
                writable = mask if field_id == 233 else mask & ~background[area]
                layers[STATIC][area][writable] = words[i][writable]
    for key, layer in layers.items():
        # Restore opaque cutouts against the scene. Light must stay on black
        # because the PS1 blend operation still happens at draw time.
        if key != STATIC and not key.translucent:
            layer[layer == 0] = layers[STATIC][layer == 0]
    return {k: rgb(v) for k, v in layers.items()}, owners
