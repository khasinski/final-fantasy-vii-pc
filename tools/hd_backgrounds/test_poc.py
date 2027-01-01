#!/usr/bin/env python3
"""Exercise the local catalog, real portable CLI and the Disc 1 atlases."""

import hashlib
import io
import json
import os
import shutil
import subprocess
import tempfile
import threading
import unittest
import urllib.request
import zipfile
from pathlib import Path

from serve_poc import ARCHIVE, LATEST, OUTPUT, server

PACKETS = dict(enumerate((1115, 1280, 1316, 1211, 1025, 453, 1543, 1667, 1550, 1708), start=116))
PACKETS.update({
    66: 273,
    67: 273,
    68: 842,
    69: 842,
    70: 842,
    71: 842,
    72: 842,
    73: 796,
    74: 1183,
    75: 1183,
    76: 459,
    77: 252,
    78: 1012,
    79: 508,
    80: 579,
    81: 690,
    82: 655,
    83: 1061,
    84: 706,
    85: 698,
    86: 1090,
    87: 584,
    88: 1045,
    89: 1142,
    90: 940,
    91: 1254,
    126: 1330,
    127: 827,
    128: 1169,
    129: 1540,
    130: 1660,
    131: 1560,
    132: 1708,
    133: 890,
    134: 1712,
    135: 1228,
    136: 295,
    137: 392,
    138: 580,
    139: 944,
    140: 861,
    141: 903,
    142: 619,
    143: 1004,
    144: 1174,
    145: 1137,
    146: 353,
    147: 669,
    148: 939,
    149: 1043,
    150: 732,
    151: 1661,
    152: 885,
    153: 925,
    154: 917,
    155: 854,
    156: 1310,
    157: 1273,
    158: 1146,
    159: 1405,
    160: 583,
    161: 384,
    162: 612,
    163: 345,
    164: 193,
    165: 300,
    166: 538,
    167: 672,
    168: 1102,
    169: 1256,
    170: 474,
    171: 458,
    172: 1308,
    173: 1386,
    174: 983,
    175: 575,
    176: 240,
    177: 1559,
    178: 488,
    179: 512,
    180: 465,
    181: 406,
    182: 614,
    183: 658,
    184: 957,
    185: 440,
    186: 774,
    187: 833,
    188: 530,
    189: 386,
    190: 621,
    191: 1415,
    192: 1217,
    193: 1504,
    194: 367,
    195: 1672,
    196: 357,
    197: 550,
    198: 288,
    199: 625,
    200: 299,
    201: 242,
    202: 366,
    203: 258,
    204: 608,
    205: 1500,
    206: 1397,
    207: 1355,
    208: 742,
    209: 633,
    210: 1037,
    211: 725,
    212: 1441,
    213: 588,
    214: 609,
    216: 1123,
    218: 1468,
    219: 1274,
    220: 1495,
    222: 864,
    223: 697,
    224: 567,
    225: 873,
    226: 445,
    227: 461,
    228: 328,
    229: 1341,
    230: 1792,
    231: 1358,
    232: 519,
    233: 1176,
    234: 1025,
    235: 521,
    236: 609,
    237: 357,
    238: 715,
    239: 983,
    240: 651,
    241: 1180,
    242: 1245,
    243: 522,
    244: 525,
    245: 1335,
    246: 537,
    247: 1259,
    248: 1111,
    249: 760,
    250: 1338,
    251: 634,
    252: 631,
    253: 442,
    254: 673,
    255: 634,
    256: 1191,
    257: 1162,
    258: 676,
    259: 1120,
    260: 995,
    261: 400,
    262: 1408,
    263: 1196,
    264: 1596,
    266: 1257,
    267: 484,
    268: 995,
    269: 591,
    270: 575,
    271: 696,
    272: 369,
    273: 866,
    274: 940,
    275: 940,
    276: 613,
    277: 938,
    278: 942,
    279: 348,
    280: 571,
    281: 571,
    282: 1315,
    283: 1315,
    284: 1488,
    285: 1315,
    286: 686,
    287: 855,
    288: 732,
    289: 851,
    290: 1191,
    291: 1191,
    292: 1702,
    293: 1702,
    294: 691,
    295: 775,
    296: 208,
    297: 860,
    298: 1189,
    299: 1209,
    300: 1297,
    301: 416,
    302: 345,
    303: 988,
    304: 754,
    305: 735,
    306: 754,
    307: 702,
    308: 341,
    309: 379,
    310: 356,
    311: 1777,
    312: 1728,
    313: 1629,
    314: 1348,
    315: 1648,
    316: 577,
    317: 1178,
    318: 1059,
    319: 1631,
    320: 799,
    321: 1736,
    322: 1620,
    323: 1464,
    324: 1445,
    325: 1333,
    326: 888,
    327: 923,
    328: 715,
    329: 405,
    330: 862,
    331: 402,
    332: 608,
    333: 435,
    334: 494,
    335: 1464,
    336: 444,
    337: 411,
    338: 590,
    339: 412,
    340: 212,
    341: 425,
    342: 404,
    343: 1265,
    344: 840,
    345: 1100,
    347: 300,
    348: 807,
    349: 1058,
    350: 1171,
    351: 1152,
    352: 1678,
    353: 318,
    354: 376,
    355: 1476,
    356: 1022,
    358: 543,
    359: 280,
    360: 1627,
    361: 921,
    362: 1389,
    363: 657,
    364: 660,
    365: 710,
    366: 577,
    367: 697,
    368: 794,
    369: 766,
    370: 1567,
    371: 888,
    372: 1385,
    373: 941,
    374: 695,
    375: 731,
    376: 926,
    377: 569,
    378: 678,
    379: 1340,
    380: 767,
    381: 589,
    382: 1473,
    383: 1676,
    384: 1319,
    385: 677,
    386: 564,
    387: 356,
    388: 412,
    389: 597,
    390: 403,
    391: 630,
    392: 552,
    393: 486,
    394: 368,
    395: 907,
    396: 984,
    397: 354,
    398: 1126,
    399: 807,
    400: 507,
    401: 987,
    402: 1630,
    404: 1487,
    405: 748,
    406: 755,
    407: 939,
    408: 946,
    409: 741,
    411: 547,
    412: 763,
    413: 1190,
    414: 1455,
    415: 1199,
    416: 785,
    417: 571,
    418: 1022,
    419: 790,
    420: 1421,
    421: 1517,
    422: 922,
    423: 1340,
    424: 1620,
    425: 1476,
    426: 1566,
    427: 1196,
    428: 2200,
    429: 886,
    430: 604,
    431: 756,
    432: 435,
    433: 692,
    434: 1683,
    435: 1683,
    436: 1409,
    437: 747,
    438: 689,
    439: 760,
    440: 738,
    441: 1432,
    442: 1432,
    443: 1755,
    444: 652,
    445: 860,
    446: 954,
    447: 383,
    448: 628,
    449: 725,
    450: 1281,
    451: 1326,
    452: 1281,
    453: 304,
    454: 214,
    455: 287,
    456: 340,
    457: 1215,
    458: 1435,
    459: 1369,
    460: 1134,
    461: 734,
    462: 716,
    463: 898,
    464: 1395,
    465: 300,
    466: 622,
    467: 939,
    468: 1692,
    469: 407,
    470: 758,
    471: 1713,
    472: 435,
    473: 1705,
    474: 1009,
    475: 297,
    476: 397,
    477: 342,
    478: 1318,
    479: 1342,
    480: 1000,
    481: 1088,
    482: 1088,
    483: 267,
    484: 989,
    485: 359,
    486: 732,
    487: 905,
    488: 465,
    489: 292,
    490: 292,
    491: 1160,
    492: 1101,
    493: 1101,
    494: 460,
    495: 344,
    496: 347,
    497: 906,
    498: 300,
    499: 771,
    500: 1449,
    501: 1396,
    502: 2494,
    503: 660,
    504: 587,
    505: 1684,
    506: 1556,
    507: 1653,
    508: 1147,
    509: 637,
    510: 637,
    511: 850,
    512: 509,
    513: 299,
    514: 992,
    515: 1033,
    516: 428,
    517: 885,
    518: 1560,
    519: 393,
    520: 353,
    521: 365,
    522: 738,
    523: 502,
    524: 773,
    525: 1402,
    526: 911,
    527: 332,
    528: 920,
    529: 660,
    530: 448,
    531: 1087,
    532: 993,
    533: 192,
    534: 747,
    535: 966,
    536: 993,
    537: 983,
    538: 256,
    539: 836,
    540: 380,
    541: 673,
    542: 294,
    543: 294,
    544: 1190,
    545: 1726,
    546: 1763,
    547: 1627,
    548: 1440,
    549: 1283,
    550: 1062,
    551: 1630,
    552: 410,
    553: 908,
    554: 1027,
    555: 923,
    556: 803,
    557: 1350,
    558: 902,
    559: 749,
    560: 870,
    561: 1696,
    562: 1757,
    563: 348,
    564: 552,
    565: 469,
    566: 523,
    567: 556,
    568: 723,
    569: 320,
    570: 367,
    572: 313,
    573: 337,
    574: 337,
    575: 282,
    576: 306,
    577: 290,
    578: 288,
    579: 2139,
    580: 461,
    581: 318,
    582: 408,
    583: 125,
    584: 108,
    585: 210,
    586: 328,
    587: 601,
    588: 766,
    589: 724,
    590: 652,
    591: 732,
    592: 496,
    593: 469,
    594: 326,
    595: 300,
    596: 516,
    597: 317,
    598: 371,
    599: 1261,
    600: 1763,
    601: 1076,
    602: 763,
    603: 351,
    604: 1304,
    605: 370,
    606: 1394,
    607: 563,
    608: 830,
    609: 441,
    610: 584,
    611: 1752,
    612: 1752,
    613: 774,
    614: 340,
    615: 300,
    616: 414,
    617: 955,
    618: 618,
    619: 1464,
    620: 1363,
    621: 1132,
    622: 1266,
    623: 1190,
    624: 1250,
    625: 1406,
    626: 467,
    627: 1199,
    628: 1454,
    629: 637,
    630: 1673,
    631: 1687,
    632: 726,
    633: 799,
    634: 1177,
    635: 1572,
    636: 925,
    637: 1479,
    638: 1250,
    639: 627,
    640: 553,
    641: 844,
    642: 603,
    643: 245,
    644: 549,
    645: 1323,
    646: 1611,
    647: 1575,
    648: 1666,
    649: 1491,
    650: 825,
    651: 902,
    652: 522,
    653: 898,
    654: 1658,
    655: 1021,
    656: 1010,
    657: 1177,
    658: 330,
    659: 1872,
    660: 318,
    661: 1232,
    662: 1589,
    663: 981,
    664: 792,
    665: 1953,
    666: 865,
    667: 606,
    668: 309,
    669: 300,
    670: 900,
    671: 900,
    672: 1374,
    673: 969,
    674: 1225,
    675: 1261,
    676: 326,
    677: 1129,
    678: 391,
    679: 343,
    680: 1520,
    681: 321,
    682: 329,
    683: 727,
    684: 332,
    686: 837,
    687: 421,
    688: 569,
    689: 1083,
    690: 1687,
    691: 1685,
    692: 1089,
    693: 1227,
    694: 873,
    695: 403,
    696: 1052,
    697: 423,
    698: 391,
    699: 650,
    700: 852,
    701: 2128,
    702: 1226,
    703: 822,
    704: 708,
    705: 1107,
    706: 1027,
    707: 360,
    708: 1200,
    709: 671,
    710: 700,
    711: 760,
    712: 1780,
    713: 1780,
    714: 1791,
    715: 782,
    716: 995,
    717: 582,
    718: 667,
    719: 568,
    720: 838,
    721: 605,
    722: 641,
    723: 1200,
    724: 1200,
    725: 553,
    726: 682,
    727: 845,
    728: 453,
    729: 309,
    730: 259,
    731: 506,
    732: 960,
    733: 1140,
    734: 935,
    735: 300,
    736: 747,
    737: 482,
    738: 724,
    739: 590,
    740: 768,
    741: 1731,
    742: 2071,
    744: 1430,
    745: 2255,
    746: 809,
    747: 1453,
    748: 2229,
    749: 812,
    750: 640,
    751: 1692,
    752: 183,
    753: 1334,
    754: 1502,
    755: 1475,
    756: 1690,
    757: 1676,
    758: 1629,
    759: 1645,
    760: 1028,
    761: 1782,
    762: 1752,
    763: 1500,
    764: 1657,
    765: 225,
    766: 623,
    767: 358,
    768: 1003,
    771: 252,
    772: 955,
    773: 300,
    774: 410,
    775: 374,
    777: 358,
    778: 747,
    779: 516,
    780: 1589,
    781: 669,
    782: 580,
    783: 1714,
    784: 348,
    785: 536,
    786: 220,
})
KEY = "2c564fca310b9f49"
NATIVE = OUTPUT.parent / "native"
BINARY = Path(os.environ.get("FF7_TEST_HD_BINARY", NATIVE / "final-fantasy-vii-pc")).resolve()


class PackTest(unittest.TestCase):
    def setUp(self):
        httpd = server(0)
        self.addCleanup(httpd.server_close)
        thread = threading.Thread(target=httpd.serve_forever, daemon=True)
        thread.start()
        self.addCleanup(thread.join)
        self.addCleanup(httpd.shutdown)
        self.base = f"http://127.0.0.1:{httpd.server_port}"

    def test_download(self):
        with urllib.request.urlopen(self.base + LATEST, timeout=5) as response:
            catalog = json.load(response)
        self.assertEqual(catalog["url"], self.base + "/" + ARCHIVE)
        # Stream large chapters to a private file instead of holding two
        # full ZIPs in memory during the downloader test.
        data = tempfile.TemporaryFile(dir=OUTPUT)
        self.addCleanup(data.close)
        digest = hashlib.sha256()
        with urllib.request.urlopen(catalog["url"], timeout=30) as response:
            while chunk := response.read(1024 * 1024):
                data.write(chunk)
                digest.update(chunk)
        self.assertEqual(data.tell(), catalog["bytes"])
        self.assertEqual(digest.hexdigest(), catalog["sha256"])
        with zipfile.ZipFile(data) as pack:
            manifest = json.loads(pack.read("manifest.json"))
            self.assertEqual(manifest["version"], catalog["version"])
            entries = manifest["atlases"]
            self.assertEqual(manifest, json.loads((OUTPUT / "manifest.json").read_text()))
            self.assertCountEqual([e["field_id"] for e in entries], PACKETS.keys())
            members = {"manifest.json"}
            for entry in entries:
                field = entry["field_id"]
                key = 0xCBF29CE484222325
                for c in f"ff7-field-{field:04}".encode():
                    key = (key ^ c) * 0x100000001B3 % (1 << 64)
                key = f"{key:016x}"
                self.assertEqual(entry["key"], key)
                report = entry["registration"]
                self.assertEqual(report["packets"], PACKETS[field])
                # The full release must meet the polish targets even when
                # a field passed without a local alignment recipe.
                self.assertGreaterEqual(report["inliers"], 35, field)
                self.assertGreaterEqual(report["matches_within_6px"], 12)
                self.assertLess(report["median_accepted_4x_px"], 1.2, field)
                if "alignment" in report:
                    recipe = report["alignment"]
                    for k in ("source_sha256", "generated_sha256"):
                        self.assertEqual(recipe[k], report[k])
                    self.assertGreater(recipe["sigma"], 0)
                    self.assertIn(recipe.get("factor", 1), (1, 2))
                    if recipe.get("phase_alignment") is not None:
                        for k in ("source_sha256", "generated_sha256"):
                            self.assertEqual(recipe["phase_alignment"][k], report[k])
                edit_path = Path(__file__).parent / "corrections" / f"{field:04}.json"
                if edit_path.exists():
                    edit = json.loads(edit_path.read_text())
                    self.assertEqual(report["correction"], edit)
                    for k in ("source_sha256", "generated_sha256"):
                        self.assertEqual(report[k], edit[k])
                if field == 117:
                    self.assertEqual(key, KEY)
                self.assertEqual(entry["file"], key + "." + catalog["format"])
                self.assertEqual(
                    entry["reference_file"], key + (".ref.png" if catalog["format"] == "webp" else ".png")
                )
                for file, digest in (("file", "atlas_sha256"), ("reference_file", "reference_sha256")):
                    members.add(entry[file])
                    self.assertEqual(hashlib.sha256(pack.read(entry[file])).hexdigest(), entry[digest])
            self.assertCountEqual(pack.namelist(), members)

    def test_cells(self):
        for entry in json.loads((OUTPUT / "manifest.json").read_text())["atlases"]:
            with self.subTest(field=entry["field_id"]):
                self.check_cells(entry)

    def check_cells(self, entry):
        try:
            import numpy as np
            from PIL import Image
        except ImportError:
            self.skipTest("Use uv run --with numpy --with pillow for the disc pixel test")
        from field import DEFAULT_CUE, FIELDS, STATIC, contexts, extract, region, rgb

        field_id = entry["field_id"]
        tiles, words = extract(Path(os.environ.get("FF7_DISC", DEFAULT_CUE)), field_id)
        count = PACKETS[field_id]
        columns = max(16, (count + 119) // 120)
        rows = (count + columns - 1) // columns
        self.assertLessEqual(columns, 21)
        self.assertLessEqual(rows * 68, 8192)
        self.assertEqual(len(tiles), count)
        if field_id == 117:
            self.assertEqual(
                hashlib.sha256(words.astype("<u2").tobytes()).hexdigest(),
                "18b7177e71f1aa3ab3e853ff3ab1c6fae821304764b573922bcf8489ffdd98ae",
            )
            self.assertEqual([tiles[i].page for i in (0, 751, 752, 1279)], [134, 138, 182, 140])
        with zipfile.ZipFile(OUTPUT / ARCHIVE) as pack:

            def read(name):
                return np.array(Image.open(io.BytesIO(pack.read(name))).convert("RGB"))

            material = read(entry["file"])
            if entry["file"].endswith(".webp"):
                reference = read(entry["reference_file"])
            else:
                material, reference = np.vsplit(material, 2)

        def unpack(plane):
            self.assertEqual(plane.shape, (rows * 68, columns * 68, 3))
            cells = plane.reshape(rows, 68, columns, 68, 3).transpose(0, 2, 1, 3, 4).reshape(-1, 68, 68, 3)
            core = cells[:, 2:-2, 2:-2]
            expected = np.pad(core, ((0, 0), (2, 2), (2, 2), (0, 0)), mode="edge")
            self.assertTrue(np.array_equal(cells, expected))
            self.assertFalse(core[count:].any())
            return core[:count]

        hd, ref = unpack(material), unpack(reference)
        self.assertTrue(np.array_equal(ref, rgb(words).repeat(4, axis=1).repeat(4, axis=2)))
        self.assertFalse(np.array_equal(hd, ref))

        layers, owners = contexts(tiles, words, field_id)
        report = entry["registration"]
        self.assertEqual(report["cutout_padding"], "static_rgb_1px")
        folder = OUTPUT if field_id == 117 else OUTPUT / FIELDS[field_id]
        with Image.open(folder / "registered.png") as im:
            scene = np.array(im.convert("RGB"))
        matte = report["hidden_matte_rgb555"]
        if field_id in (117, 118):
            self.assertEqual(matte, 0x03E0 if field_id == 117 else 0x001F)
        else:
            colors = set()
            for i, key, mask in owners:
                if not key.parameter and key.stack:
                    colors.update(words[i][mask].tolist())
            # Independent counts from the US Disc 1 packets. The special
            # fill colors must affect only this many buried texels.
            counts = {
                172: 16409, 197: 17119, 199: 14119, 200: 6590, 202: 7016,
                204: 19958, 208: 13748, 209: 8934, 211: 235, 353: 1565,
                373: 24928, 389: 8039, 411: 13462, 431: 18110, 432: 16175,
                504: 2268, 652: 768, 725: 254, 726: 999,
            }
            primary = colors & {31, 992, 31744, 1023, 31775, 32736}
            self.assertTrue(primary <= set(matte) <= colors)
            self.assertEqual(matte, sorted(set(matte)))
            extra = sorted(set(matte) - primary)
            if field_id in counts:
                total = sum(
                    np.count_nonzero(mask & np.isin(words[i], extra))
                    for i, key, mask in owners if not key.parameter and key.stack
                )
                self.assertEqual(total, counts[field_id])
            else:
                self.assertFalse(extra)
        hidden_count = 0
        for i, key, mask in owners:
            if key.parameter or not key.stack:
                continue
            hidden = mask & np.isin(words[i], matte)
            hidden_count += np.count_nonzero(hidden)
            guard = hidden.repeat(4, axis=0).repeat(4, axis=1)
            self.assertTrue(np.array_equal(hd[i][guard], scene[region(tiles[i], 4)][guard]))
        if field_id in (117, 118):
            self.assertEqual(hidden_count, 9962 if field_id == 117 else 22146)
        # These US fields split a single steady light between two
        # complementary packets. Verify the pair using disc words alone.
        pair_count = {186: 4, 418: 1, 506: 40, 507: 71}.get(field_id, 0)
        self.assertEqual(report.get("split_light_pairs", 0), pair_count)
        partners = {}
        if pair_count:
            groups = {}
            for i, t in enumerate(tiles):
                if t.parameter == 128 and not t.state and (t.page & 96) == 32:
                    groups.setdefault((t.x, t.y, t.depth), []).append(i)
            for group in groups.values():
                if len(group) == 2:
                    a, b = group
                    if words[a].any() and words[b].any() and np.array_equal(words[a] == 0, words[b] != 0):
                        if np.all((words[a] | words[b]) >= 0x8000):
                            partners[a], partners[b] = b, a
            self.assertEqual(len(partners), 2 * pair_count)
        # Only one bilinear sample outside native coverage may contain
        # hidden RGB. Black STP texels are occupied, unlike word zero.
        for i, t in enumerate(tiles):
            inside = (words[i] != 0).repeat(4, axis=0).repeat(4, axis=1)
            self.assertFalse(hd[i][inside & ~ref[i].any(axis=2)].any())
            if inside.all():
                continue
            if t.parameter & 128 and i not in partners:
                self.assertFalse(hd[i][~inside].any())
                continue
            padded = np.pad(inside, 1)
            neighbors = np.lib.stride_tricks.sliding_window_view(padded, (3, 3))
            rim = ~inside & neighbors.any(axis=(2, 3))
            neighbor = hd[partners[i]] if i in partners else scene[region(t, 4)]
            self.assertTrue(np.array_equal(hd[i][rim], neighbor[rim]), f"Rim of cell {i}")
            self.assertFalse(hd[i][~inside & ~rim].any())
        self.assertEqual(report["source_sha256"], hashlib.sha256(layers[STATIC].tobytes()).hexdigest())
        self.assertEqual(report["layers"], len(layers))
        if 139 <= field_id <= 142:
            self.assertEqual(report["switch_cutouts"], [[6, 16, [0, 255, 255]]])
            r, g, b = scene.transpose(2, 0, 1)
            self.assertFalse(((r < 32) & (g > 224) & (b > 224)).any(), "Cyan under train door")
        if field_id in (174, 216, 219, 407, 582):
            expected = [[1, 1, [0, 255, 255]]] if field_id == 407 else []
            self.assertEqual(report.get("switch_cutouts", []), expected)
        if field_id == 582:
            # Switch 6 paints ON over a green OFF legend. Treating the
            # letters as a green cutout baked ON into both poses.
            off, on = [], []
            for i, key, mask in owners:
                if key.stack or key.parameter not in (0, 6):
                    continue
                y, x = np.where(mask)
                keep = ((x + tiles[i].x >= 212) & (x + tiles[i].x < 240)
                        & (y + tiles[i].y >= 48) & (y + tiles[i].y < 80))
                x, y = x[keep], y[keep]
                src = ref[i, y * 4, x * 4].astype(int)
                pixels = hd[i, y * 4 + 2, x * 4 + 2].astype(int)
                r, g, b = src.T
                if key == STATIC:
                    off.extend(pixels[(g > r + 75) & (g > b + 75)])
                else:
                    on.extend(pixels[(r > 175) & (g > 140) & (b < 75)])
            for sample in (off, on):
                self.assertGreater(len(sample), 24)
            r, g, b = np.array(off).T
            self.assertGreater(np.mean((g > r + 50) & (g > b + 50)), .8)
            r, g, b = np.array(on).T
            self.assertGreater(np.mean((r > 160) & (g > 110) & (b < 100)), .8)
        if "correction" in report:
            # Every visible corrected texel in the ZIP must sample the
            # reviewed correction while retaining its original packet index.
            depth = report["correction"].get("depth")
            checked = 0
            for i, key, mask in owners:
                if key != STATIC or (depth is not None and tiles[i].depth != depth):
                    continue
                visible = mask.repeat(4, axis=0).repeat(4, axis=1) & ref[i].any(axis=2)
                expected = scene[region(tiles[i], 4)][visible]
                self.assertTrue(np.array_equal(hd[i][visible], expected))
                checked += len(expected)
            self.assertGreater(checked, 0)
        if field_id == 497:
            # Some portal light packets overlap the lettering. Check that
            # the switches actually sample the same print inside the signs.
            patch = report["correction"]["patches"][0]
            self.assertEqual(
                [item["word"] for item in patch["regions"]],
                "EVENT SQUARE SPEED SQUARE ROUND SQUARE GHOST SQUARE INFO "
                "BATTLE SQUARE WONDER SQUARE CHOCOBO SQUARE".split(),
            )
            x, y, w, h = patch["crop_4x"]
            yy, xx = np.ogrid[:h, :w]
            printed = np.zeros(scene.shape[:2], bool)
            for item in patch["regions"]:
                inside = np.ones((h, w), bool)
                quad = item["to"]
                for (u, v), (a, b) in zip(quad, quad[1:] + quad[:1]):
                    inside &= (a - u) * (yy - v) - (b - v) * (xx - u) > 0
                ink = scene[y:y+h, x:x+w][inside]
                self.assertGreater(len(ink), 1000)
                self.assertGreater(np.mean(ink[:, 1] > 170), .1, item["word"])
                self.assertGreater(np.mean(ink[:, 1] < 100), .3, item["word"])
                printed[y:y+h, x:x+w] |= inside
            covered = set()
            for i, key, mask in owners:
                if not key.parameter or key.translucent:
                    continue
                area = region(tiles[i])
                diff = layers[key][area].astype(int) - layers[STATIC][area]
                stable = mask & (np.abs(diff).max(axis=2) <= 33)
                rect = region(tiles[i], 4)
                samples = stable.repeat(4, 0).repeat(4, 1) & printed[rect] & ref[i].any(axis=2)
                if samples.any():
                    self.assertTrue(np.array_equal(hd[i][samples], scene[rect][samples]), i)
                    covered.add(key.parameter)
            self.assertTrue({3, 4, 5} <= covered)
        assigned = np.zeros_like(words)
        stacks = np.zeros_like(words)
        for i, key, mask in owners:
            assigned[i] += mask
            stacks[i][mask] = key.stack
        self.assertTrue(np.array_equal(assigned, words != 0))
        # Test all animated effects directly in the decoded ZIP. Two phases
        # may have different coverage and may use different CLUTs.
        groups = {}
        for i, t in enumerate(tiles):
            if t.state:
                group = (t.parameter, (t.page >> 5) & 3, t.x, t.y)
                for other in groups.setdefault(group, []):
                    if t.state == tiles[other].state:
                        continue
                    # A moving silhouette can put the same transparent
                    # sample inside the filter rim in only one phase.
                    # The rim was checked against the scene above. Compare
                    # stationary samples actually drawn in both phases.
                    # In colne_6 the deeper packet in one pose coincides
                    # with the front packet of another. Compare like depths
                    # within each stack, just as the painter locks phases.
                    both = (words[i] != 0) & (words[other] != 0) & (stacks[i] == stacks[other])
                    same = np.all(ref[i] == ref[other], axis=2) & both.repeat(4, 0).repeat(4, 1)
                    self.assertTrue(
                        np.array_equal(hd[i][same], hd[other][same]),
                        f"Changed stationary texels in cells {i} and {other}",
                    )
                groups[group].append(i)
        if field_id != 117:
            return

        # Widescreen slides at the boundaries. Check the entire 512x512 room,
        # including all four corners, with the original packet geometry.
        coverage = np.zeros((512, 512), bool)
        fans = {1: {}, 2: {}}
        for i, t in enumerate(tiles):
            if t.parameter == 0:
                coverage[region(t)] = True
            elif t.parameter == 2:
                fans[t.state][(t.x, t.y)] = i
        self.assertTrue(coverage.all())
        self.assertEqual(len(fans[1]), 24)
        self.assertEqual(fans[1].keys(), fans[2].keys())
        changed = 0
        for position, first in fans[1].items():
            second = fans[2][position]
            active = words[first] != 0
            self.assertTrue(np.array_equal(active, words[second] != 0))
            base = layers[STATIC][region(tiles[first])]
            self.assertTrue(base[active].any(axis=1).all(), f"Missing fan underlay at {position}")
            changed += np.count_nonzero(hd[first] != hd[second])
        self.assertGreater(changed, 0)

    @unittest.skipUnless(BINARY.is_file(), "Build the native downloader to exercise CLI installation")
    def test_portable_install(self):
        with tempfile.TemporaryDirectory(dir=OUTPUT) as tmp:
            game = shutil.copy2(BINARY, tmp)
            env = dict(os.environ, FF7_HD_SERVER=self.base, PSYZ_HEADLESS="1", NO_PROXY="127.0.0.1")
            env.pop("FF7_HD_BACKGROUNDS", None)
            env.pop("FF7_SETTINGS", None)

            def run(flag):
                return subprocess.run([game, "--portable", flag], cwd=tmp, env=env, timeout=180, check=False)

            self.assertEqual(run("--download-backgrounds").returncode, 0)
            root = Path(tmp) / "userdata/mods/hd-backgrounds"
            active = json.loads((root / "active.json").read_text())
            self.assertEqual(active["sha256"], json.loads((OUTPUT / "latest.json").read_text())["sha256"])
            self.assertEqual(run("--verify-backgrounds").returncode, 0)
            if os.environ.get("FF7_TEST_HD_GPU") == "1":
                subset = os.environ.get("FF7_TEST_HD_FIELDS")
                for field in (map(int, subset.split(",")) if subset else PACKETS):
                    self.assertIn(field, PACKETS)
                    with self.subTest(field=field):
                        self.check_renderer(game, Path(tmp), env, field)
            pack = root / active["directory"]
            entry = json.loads((pack / "manifest.json").read_text())["atlases"][-1]
            (pack / entry["reference_file"]).write_bytes(b"corrupt")
            self.assertNotEqual(run("--verify-backgrounds").returncode, 0)

    def check_renderer(self, game, work, env, field):
        """A successful GPU upload alone cannot prove that sprites select the atlas."""
        import numpy as np
        from field import DEFAULT_CUE
        from PIL import Image

        # Wait through the opening movie and train zoom. Read multiple video
        # fields because some builds capture a blank back buffer on alternate
        # fields even with HD off. Report this separately from atlas selection.
        # The Shinra stairs open on dialogue over black. On the 60th
        # floor a monitor movie precedes the field geometry.
        # Sample the Battle Square floor before battle, and md_e1 before
        # the white flash and automatic transition to a different atlas.
        frame = {
            116: 8700, 183: 2050, 230: 3300, 239: 1560, 240: 1560,
            283: 433, 292: 450, 335: 1100, 359: 731, 502: 368, 528: 382, 665: 520,
            689: 413, 692: 437, 694: 455,
            742: 420, 745: 605, 766: 445,
        }.get(field, 700)
        scale = int(os.environ.get("FF7_TEST_HD_SCALE", "4"))
        self.assertIn(scale, (4, 8))
        # Battle Square starts the camera pan at different video fields
        # across processes. Sample the pan up to the battle transition.
        if field == 502:
            sample = range(frame, 467, 6)
        elif field == 665:
            # The snow field cycles between bright and dark lighting.
            # Keep the timestamps paired while sampling several phases.
            sample = range(frame, 760, 20)
        elif field == 745:
            # The ladder shot can briefly switch to a 368px viewport.
            sample = range(frame, 751, 10)
        elif field in (689, 692, 694):
            # The snowstorm periodically whites out the entire cliff.
            sample = range(frame, frame + 288, 13)
        else:
            sample = range(frame, frame + 8)
        settings = work / "settings.txt"
        env.setdefault("FF7_ENGINE_DIR", str(NATIVE / "versions"))
        env.update(
            FF7_SETTINGS=str(settings),
            FF7_DISC=str(Path(env.get("FF7_DISC", DEFAULT_CUE)).resolve()),
            PSYZ_HEADLESS="gpu",
            SDL_AUDIODRIVER="dummy",
            FF7_START=f"1:{field}",
            FF7_PAD="100:800,110:0,250:1000,255:0,300:20,305:0,380:20,385:0",
            FF7_CAPTURE_AT=",".join(map(str, sample)),
            FF7_FRAME_LIMIT=str(sample.stop),
            FF7_CAPTURE="field",
        )
        if field in (183, 230):
            env["FF7_PAD"] += "".join(f",{n}:20,{n+8}:0" for n in range(450, frame, 36))
        frames = []
        arena = {}
        for enabled in ("Off", "On"):
            settings.write_text(
                f"resolution = {scale}x\nwidescreen = On\nskip-intro = On\nskip-movies = On\nspeed = 4x\nhd-backgrounds = {enabled}\nvsync = Off\n"
            )
            captures = {n: work / f"field.{n}.ppm" for n in sample}
            for path in captures.values():
                path.unlink(missing_ok=True)
            proc = subprocess.run(
                [game, "--portable"], cwd=work, env=env, timeout=150, check=True, capture_output=True
            )
            if enabled == "On":
                entries = json.loads((OUTPUT / "manifest.json").read_text())["atlases"]
                key = next(e["key"] for e in entries if e["field_id"] == field)
                log = proc.stderr + proc.stdout
                self.assertIn(f"HD sprite atlas {key}".encode(), log)
                self.assertEqual(log.rsplit(b"HD sprite atlas ", 1)[1][:16], key.encode(),
                                 "Direct start switched to a different field during capture")
            else:
                self.assertNotIn(b"HD sprite atlas ", proc.stderr + proc.stdout)
            visible = {}
            for n, path in captures.items():
                with Image.open(path) as im:
                    pixels = np.array(im)
                    if field == 502:
                        # A swirl or loading screen has no intact red ring
                        # between the pink trenches. Require both landmarks.
                        r, g, b = pixels[::8, ::8, :3].astype(np.int16).transpose(2, 0, 1)
                        ring = (r > 110) & (r > 2 * g) & (b < 75)
                        trench = (r > 160) & (b > 140) & (g < 165)
                        if ring.mean() < .01 or trench.mean() < .002:
                            continue
                        arena[enabled, n] = np.median(np.nonzero(ring)[0]) / ring.shape[0]
                    # The other back buffer can contain a lone sprite on
                    # black (mds7st1). A nonempty bounding box is insufficient.
                    if np.mean(np.any(pixels != 0, axis=2)) > 0.05:
                        visible[n] = pixels
            print(f"Field {field} HD {enabled} visible {len(visible)}/{len(sample)}", flush=True)
            frames.append(visible)
        a, b = frames
        if field == 781 and not a and not b:
            # Direct start lacks the story state for this station variant.
            # Require both its own GPU upload (above) and byte identity with
            # the playable platform. Neither establishes a visible replay.
            by_id = {e["field_id"]: e for e in entries}
            for digest in ("atlas_sha256", "reference_sha256"):
                self.assertEqual(by_id[147][digest], by_id[781][digest])
            self.skipTest("mds7st33 direct start is black in both modes. Check during story playback.")
        self.assertTrue(a, "No visible frame with HD Off")
        self.assertTrue(b, "No visible frame with HD On")
        # Adjacent video fields can show the same logic frame. Prefer an
        # exact match and never compare an empty capture to a rendered scene.
        # A visible frame during a viewport change can be narrower than
        # the requested widescreen capture. Require the full output in
        # both runs before matching timestamps. Never stretch a frame.
        viewport = (scale * 240, round(scale * 240 * 16 / 9))
        pairs = [
            (abs(i - j), i, j) for i in a for j in b
            if a[i].shape[:2] == b[j].shape[:2] == viewport
        ]
        self.assertTrue(pairs, f"No visible frame pair at {viewport[1]}×{viewport[0]}")
        delta, i, j = min(pairs)
        if field == 502:
            # Use only the red ring's position to select the pair. A
            # pixel-difference minimum can favor the frozen battle buffer.
            poses = [
                (abs(ya - yb) + .1 * abs(ya + yb - .84), x, y)
                for gap, x, y in pairs if gap <= 84
                for ya, yb in [(arena["Off", x], arena["On", y])]
            ]
            self.assertTrue(poses, "No matching arena sequence")
            _, i, j = min(poses)
            print(f"Field {field} camera frames off/on {i}/{j}", flush=True)
        else:
            self.assertLessEqual(delta, 1)
        if field == 742:
            # Among timestamp ties compare the closest camera poses.
            costs = [
                (np.mean(np.abs(a[x][::12, ::12].astype(np.int16) - b[y][::12, ::12])), x, y)
                for gap, x, y in pairs if gap == delta and a[x].shape == b[y].shape
            ]
            self.assertTrue(costs, "No matching viewport in the camera sequence")
            _, i, j = min(costs)
            print(f"Field {field} camera frames off/on {i}/{j}", flush=True)
        if field in (140, 141, 142, 665):
            # The train alarm and snow flashes start at slightly different
            # times. Break timestamp ties by matching the lighting phase.
            levels_a = {n: frame.mean() for n, frame in a.items()}
            levels_b = {n: frame.mean() for n, frame in b.items()}
            _, i, j = min(
                (abs(levels_a[x] - levels_b[y]), x, y) for gap, x, y in pairs if gap == delta
            )
        if field in (689, 692, 694):
            # Prefer matching exposures where both views have detail.
            # Choose without looking at the HD-vs-original pixel diff.
            def exposure(x, y):
                left, right = a[x][::10, ::10], b[y][::10, ::10]
                return abs(left.mean() - right.mean()) - .1 * min(left.std(), right.std())

            _, i, j = min((exposure(x, y), x, y) for gap, x, y in pairs if gap == delta)
        normal, hd = a[i], b[j]
        self.assertEqual(normal.shape, hd.shape)
        self.assertLess(np.mean(np.abs(normal.astype(np.int16) - hd)), 25, "Unrelated scenes")
        height, width = hd.shape[:2]
        self.assertEqual(height, scale * 240)
        self.assertAlmostEqual(width / height, 16 / 9, places=2)
        if field == 197 and scale == 8:
            # The left edge of the table with the red gloves can pick
            # up a muted cyan staircase from the buried 0x7f40 fill.
            def table_fringe(image):
                r, g, b = image[1060:1180, 670:815].transpose(2, 0, 1)
                return np.count_nonzero((r < 10) & (g > 23) & (b > 23))

            old, new = table_fringe(normal), table_fringe(hd)
            print(f"Field {field} matte pixels off/on {old}/{new}", flush=True)
            self.assertLessEqual(new, old, "Cyan edge on the Wall Market gym table")
        if field in (127, 164) or 139 <= field <= 142:
            # Look for the bridge, corridor or train door's hidden matte.
            def matte_pixels(frame):
                r, g, b = frame[:, :, :3].transpose(2, 0, 1)
                if field in (127, 164):
                    # The 4× filter can darken a one-pixel fringe.
                    green = (g < 60) if field == 164 else (g > 110)
                    return np.count_nonzero((r < 60) & green & (b > 110))
                return np.count_nonzero((r < 32) & (g > 224) & (b > 224))

            old, new = matte_pixels(normal), matte_pixels(hd)
            print(f"Field {field} matte pixels off/on {old}/{new}", flush=True)
            if old == 0:
                self.assertEqual(new, 0, "HD frame exposed the color matte")
        # Narrow fields and the blank route monitor have large black areas.
        # Require a change across a quarter of the visible content and keep
        # the absolute floor so that a few animated sprites cannot pass.
        content = np.any((normal | hd) != 0, axis=2)
        changed = np.any(normal != hd, axis=2)
        fraction = float(changed.sum() / content.sum())
        print(f"Field {field} GPU HD difference {changed.mean():.1%} ({fraction:.1%} of content)", flush=True)
        self.assertGreater(changed.mean(), 0.05, "Too few screen pixels changed")
        self.assertGreater(fraction, 0.25, "HD material was not selected")
        if field == 117:
            self.assertTrue(hd[:, :8].any() and hd[:, -8:].any(), "Empty widescreen edge")


if __name__ == "__main__":
    unittest.main()
