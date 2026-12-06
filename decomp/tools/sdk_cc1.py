"""Run the 32-bit Linux EE-GCC 991111-01 compiler proper on Windows."""
import shutil
import sys
from pathlib import Path

from qiling import Qiling
from qiling.const import QL_VERBOSE
from qiling.os.posix.syscall.mman import ql_syscall_old_mmap
from qiling.os.posix.syscall.stat import ql_syscall_fstat64


def compile_sdk(sdk, root):
    lib = root / 'lib'
    lib.mkdir()
    shutil.copyfile(sdk / 'lib/ld-2.3.6.so', lib / 'ld-linux.so.2')
    shutil.copyfile(sdk / 'lib/libc-2.3.6.so', lib / 'libc.so.6')
    compiler = root / 'cc1'
    shutil.copyfile(sdk / 'lib/gcc-lib/ee/2.9-ee-991111-01/cc1.bin', compiler)
    guest = Qiling([str(compiler), '/unit.i', '-quiet', '-O2', '-G', '0', '-o', '/unit.s'],
                   str(root), verbose=QL_VERBOSE.OFF)
    guest.os.set_syscall(90, ql_syscall_old_mmap)

    # glibc converts fstat64 to the old 32-bit stat for this compiler. Windows
    # file IDs can overflow it. Keep a stable guest identity for each host file.
    identities = {}

    def fstat(ql, fd, buf):
        result = ql_syscall_fstat64(ql, fd, buf)
        if result == 0:
            key = (bytes(ql.mem.read(buf, 8)), bytes(ql.mem.read(buf + 88, 8)))
            ino = identities.setdefault(key, len(identities) + 1)
            ql.mem.write(buf, (1).to_bytes(8, 'little'))
            ql.mem.write(buf + 88, ino.to_bytes(8, 'little'))
        return result

    guest.os.set_syscall(197, fstat)
    guest.run()
    return guest.os.exit_code


if __name__ == '__main__':
    sys.exit(compile_sdk(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()))
