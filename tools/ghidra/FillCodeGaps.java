// Finds stretches of .text not covered by any function (code reached only through function pointers
// built at runtime, e.g. RenderWare pipeline node callbacks), disassembles them, and creates a function
// wherever the instruction flow decodes cleanly. Prints one line per gap.
//@category MSSaga
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;

public class FillCodeGaps extends GhidraScript {
    @Override
    public void run() throws Exception {
        MemoryBlock text = currentProgram.getMemory().getBlock(".text");
        Listing listing = currentProgram.getListing();
        FunctionManager fm = currentProgram.getFunctionManager();
        Address a = text.getStart();
        int gaps = 0, created = 0, rejected = 0;
        while (a.compareTo(text.getEnd()) < 0) {
            if (fm.getFunctionContaining(a) != null) {
                Function f = fm.getFunctionContaining(a);
                Address next = f.getBody().getMaxAddress().add(1);
                a = next.compareTo(a) > 0 ? alignUp(next) : a.add(4);
                continue;
            }
            // start of an uncovered stretch: skip zero words (padding / nop)
            Address gapStart = a;
            while (a.compareTo(text.getEnd()) < 0 && fm.getFunctionContaining(a) == null && getInt(a) == 0)
                a = a.add(4);
            if (a.compareTo(text.getEnd()) >= 0 || fm.getFunctionContaining(a) != null)
                continue;
            gaps++;
            Address codeStart = a;
            if (getInstructionAt(codeStart) == null)
                new DisassembleCommand(codeStart, null, true).applyTo(currentProgram, monitor);
            Instruction ins = getInstructionAt(codeStart);
            boolean bad = ins == null || hasBadFlow(codeStart);
            if (!bad) {
                Function nf = createFunction(codeStart, null);
                if (nf != null) {
                    created++;
                    println(String.format("FillCodeGaps: gap at %s: created %s (%d bytes)", codeStart, nf.getName(),
                                          nf.getBody().getNumAddresses()));
                    a = alignUp(nf.getBody().getMaxAddress().add(1));
                    continue;
                }
            }
            rejected++;
            println(String.format("FillCodeGaps: gap at %s: left alone (%s)", codeStart,
                                  ins == null ? "does not disassemble" : "bad flow / not a function"));
            while (a.compareTo(text.getEnd()) < 0 && fm.getFunctionContaining(a) == null && getInt(a) != 0)
                a = a.add(4);
        }
        println(String.format("FillCodeGaps: %d code gaps, %d functions created, %d left alone", gaps, created, rejected));
    }

    private Address alignUp(Address x) {
        long o = x.getOffset();
        return x.getNewAddress((o + 3) & ~3L);
    }

    // Reject stretches whose disassembly hits bad bookmarks (undecodable bytes) within 64 instructions.
    private boolean hasBadFlow(Address start) {
        Address x = start;
        for (int i = 0; i < 64; i++) {
            Instruction ins = getInstructionAt(x);
            if (ins == null)
                return i == 0;
            if (currentProgram.getBookmarkManager().getBookmark(x, "Error", "Bad Instruction") != null)
                return true;
            String m = ins.getMnemonicString();
            if (m.equals("jr") && ins.toString().contains("ra"))
                return false;
            x = ins.getMaxAddress().add(1);
        }
        return false;
    }
}
