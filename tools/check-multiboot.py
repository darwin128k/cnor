"""Run the first bare-metal smoke target and check true kernel entry."""
import argparse
import subprocess
import sys

parser = argparse.ArgumentParser()
parser.add_argument("elf")
parser.add_argument("--qemu", default="qemu-system-i386")
args = parser.parse_args()
try:
    result = subprocess.run(
        [
            args.qemu,
            "-machine", "pc",
            "-m", "64M",
            "-display", "none",
            "-vga", "none",
            "-serial", "stdio",
            "-monitor", "none",
            "-no-reboot",
            "-net", "none",
            "-device", "isa-debug-exit,iobase=0xf4,iosize=0x04",
            "-kernel", args.elf,
        ],
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
        timeout=25,
        check=False,
    )
except subprocess.TimeoutExpired as exc:
    print(exc.stdout)
    sys.exit("CNOR did not reach the smoke-test exit device")
print(result.stdout, end="")
if result.returncode != 33 or any(marker not in result.stdout for marker in (
    "CNOR: kernel entry OK", "CNOR: timer IRQ OK", "CNOR: physical memory OK", "CNOR: virtual memory OK", "CNOR: exceptions OK", "CNOR: tasks OK", "CNOR: preemption OK", "CNOR: wait/wake OK", "CNOR: timed sleep OK"
)):
    sys.exit(f"Multiboot smoke test failed: QEMU exit {result.returncode}")
print("CNOR Multiboot smoke test passed")
