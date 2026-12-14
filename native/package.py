"""Wrap the WASM module with the documented RFM1 v1 custom sections."""
import json, sys
from pathlib import Path

def uleb(v):
    o=bytearray()
    while v>=128:
        o.append((v&127)|128);v>>=7
    o.append(v)
    return bytes(o)
def section(name,data):
    n=name.encode();payload=uleb(len(n))+n+data
    return b'\x00'+uleb(len(payload))+payload
wasm=Path(sys.argv[1]).read_bytes()
assert wasm[:8]==b'\0asm\x01\0\0\0'
manifest={"rfm1":1,"abi":6,"id":"anomaly","name":"ANOMALY OS","version":"0.1.0","license":"LicenseRef-Individual-Prototype","source_url":sys.argv[3],"authors":["Cxsta"],"built_by":"ANOMALY native core / freestanding clang","memory_mib":8}
skin={"skin":1,"theme":{"body":"#EEE9DC","key":"#EEE9DC","knob":"#292D2E","led":"#D05038","bezel":"#292D2E"}}
def j(v):return json.dumps(v,separators=(',',':')).encode()
out=wasm+section("rfm1",j(manifest))+section("rfm1.credits",b"ANOMALY OS / Cxsta. Original procedural DSP and pixel art.")+section("rfm1.skin",j(skin))
Path(sys.argv[2]).write_bytes(out)
print(sys.argv[2],len(out),"bytes")
