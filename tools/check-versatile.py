"""Run the ARM926 direct ELF smoke target in QEMU and verify real markers."""
import argparse
import os
import subprocess
import sys

parser = argparse.ArgumentParser()
parser.add_argument("elf")
parser.add_argument("--qemu", default="qemu-system-arm")
args = parser.parse_args()
env = dict(os.environ, QEMU_AUDIO_DRV="none")
try:
    result = subprocess.run(
        [
            args.qemu,
            "-machine", "versatilepb",
            "-cpu", "arm926",
            "-m", "32M",
            "-display", "none",
            "-serial", "stdio",
            "-monitor", "none",
            "-net", "none",
            "-semihosting-config", "enable=on,target=native",
            "-device", f"loader,file={args.elf},cpu-num=0",
        ],
        env=env,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        timeout=25,
        check=False,
    )
except subprocess.TimeoutExpired as exc:
    print(exc.stdout)
    sys.exit("CNOR ARM did not reach semihosting exit")
print(result.stdout, end="")
markers = (
    "CNOR ARM: kernel entry OK",
    "CNOR ARM: physical memory OK",
    "CNOR ARM: timer IRQ and deadline OK",
    "CNOR ARM: smoke OK",
)
if result.returncode != 0 or any(marker not in result.stdout for marker in markers):
    sys.exit(f"ARM Versatile smoke test failed: QEMU exit {result.returncode}")
print("CNOR ARM Versatile smoke test passed")
