"""Minimal Win32 debugger for mwccarm.exe 2.0 sp2p2 (32-bit, run under WOW64 from 64-bit Python).
Breakpoints sit on instructions that are emulated by hand, so no single-stepping is needed."""
import ctypes, ctypes.wintypes as wt, struct, subprocess, sys
k32 = ctypes.WinDLL('kernel32', use_last_error=True)
DEBUG_ONLY_THIS_PROCESS = 2
class STARTUPINFO(ctypes.Structure):
    _fields_ = [('cb', wt.DWORD), ('r', wt.LPWSTR), ('d', wt.LPWSTR), ('t', wt.LPWSTR), ('x', wt.DWORD), ('y', wt.DWORD),
                ('xs', wt.DWORD), ('ys', wt.DWORD), ('xc', wt.DWORD), ('yc', wt.DWORD), ('fa', wt.DWORD), ('fl', wt.DWORD),
                ('sw', wt.WORD), ('cb2', wt.WORD), ('r2', ctypes.c_void_p), ('i', wt.HANDLE), ('o', wt.HANDLE), ('e', wt.HANDLE)]
class PROCESS_INFORMATION(ctypes.Structure):
    _fields_ = [('hProcess', wt.HANDLE), ('hThread', wt.HANDLE), ('pid', wt.DWORD), ('tid', wt.DWORD)]
class DEBUG_EVENT(ctypes.Structure):
    _fields_ = [('code', wt.DWORD), ('pid', wt.DWORD), ('tid', wt.DWORD), ('pad', wt.DWORD), ('u', ctypes.c_byte * 160)]
class WOW64_CONTEXT(ctypes.Structure):
    _fields_ = [('ContextFlags', wt.DWORD)] + [(n, wt.DWORD) for n in 'Dr0 Dr1 Dr2 Dr3 Dr6 Dr7'.split()] + \
               [('Float', ctypes.c_byte * 112)] + [(n, wt.DWORD) for n in 'SegGs SegFs SegEs SegDs Edi Esi Ebx Edx Ecx Eax Ebp Eip SegCs EFlags Esp SegSs'.split()] + \
               [('Ext', ctypes.c_byte * 512)]
CTX_FULL = 0x10007
k32.OpenThread.restype = wt.HANDLE
class Dbg:
    def __init__(self, cmdline, cwd=None):
        si = STARTUPINFO(); si.cb = ctypes.sizeof(si); self.pi = PROCESS_INFORMATION()
        if not k32.CreateProcessW(None, ctypes.create_unicode_buffer(cmdline), None, None, True, DEBUG_ONLY_THIS_PROCESS, None, cwd, ctypes.byref(si), ctypes.byref(self.pi)):
            raise OSError(ctypes.get_last_error())
        self.h = self.pi.hProcess; self.bps = {}; self.delta = 0; self.verbose = False
    def read(self, addr, n):
        buf = ctypes.create_string_buffer(n); got = ctypes.c_size_t()
        if not k32.ReadProcessMemory(wt.HANDLE(self.h), ctypes.c_void_p(addr), buf, n, ctypes.byref(got)): return b'\0' * n
        return buf.raw
    def write(self, addr, b):
        got = ctypes.c_size_t()
        k32.WriteProcessMemory(wt.HANDLE(self.h), ctypes.c_void_p(addr), b, len(b), ctypes.byref(got))
        k32.FlushInstructionCache(wt.HANDLE(self.h), ctypes.c_void_p(addr), len(b))
    def u32(self, a): return struct.unpack('<I', self.read(a, 4))[0]
    def s16(self, a): return struct.unpack('<h', self.read(a, 2))[0]
    def u16(self, a): return struct.unpack('<H', self.read(a, 2))[0]
    def u8(self, a): return self.read(a, 1)[0]
    def cstr(self, a, n=128):
        return self.read(a, n).split(b'\0')[0].decode('latin1')
    def bp(self, addr, handler):
        """handler(dbg, ctx) must emulate the instruction at addr and set ctx.Eip past it"""
        self.bps[addr] = handler
    def run(self):
        ev = DEBUG_EVENT(); first = True; rc = None
        while True:
            if not k32.WaitForDebugEvent(ctypes.byref(ev), 0xFFFFFFFF): break
            cont = 0x00010002  # DBG_CONTINUE
            if self.verbose: print('ev', ev.code, bytes(ev.u)[:32].hex())
            if ev.code == 3:  # CREATE_PROCESS
                base = struct.unpack_from('<Q', bytes(ev.u), 24)[0]
                self.delta = base - 0x400000
                for a in self.bps: self.write(a + self.delta, b'\xcc')
            elif ev.code == 1:  # EXCEPTION
                code, = struct.unpack_from('<I', bytes(ev.u), 0)
                addr, = struct.unpack_from('<Q', bytes(ev.u), 16)
                if code == 0x4000001F and (addr - self.delta) in self.bps:
                    th = k32.OpenThread(0x1FFFFF, False, ev.tid)
                    ctx = WOW64_CONTEXT(); ctx.ContextFlags = CTX_FULL
                    k32.Wow64GetThreadContext(wt.HANDLE(th), ctypes.byref(ctx))
                    ctx.Eip = addr & 0xFFFFFFFF
                    self.bps[addr - self.delta](self, ctx)
                    k32.Wow64SetThreadContext(wt.HANDLE(th), ctypes.byref(ctx)); k32.CloseHandle(wt.HANDLE(th))
                elif code in (0x80000003, 0x4000001F): pass
                else: cont = 0x80010001  # not handled
            elif ev.code == 5:  # EXIT_PROCESS
                rc, = struct.unpack_from('<I', bytes(ev.u), 0)
                k32.ContinueDebugEvent(ev.pid, ev.tid, cont); break
            k32.ContinueDebugEvent(ev.pid, ev.tid, cont)
        return rc
