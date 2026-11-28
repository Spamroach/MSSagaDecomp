// Applies analysis/main_symbols.txt (SNR1 export table) to the program: labels for all, functions for .text entries.
// Usage (headless): -preScript ApplyMSSagaSymbols.java <path to main_symbols.txt>
//@category MSSaga
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.SourceType;
import java.io.*;
import java.nio.file.*;

public class ApplyMSSagaSymbols extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        File f = args.length > 0 ? new File(args[0]) : askFile("main_symbols.txt", "Apply");
        int labels = 0, funcs = 0;
        for (String line : Files.readAllLines(f.toPath())) {
            String[] p = line.trim().split("\s+");
            if (p.length < 3) continue;
            long a = Long.decode(p[0]);
            if (a == 0) continue;
            Address addr = toAddr(a);
            if (currentProgram.getMemory().getBlock(addr) == null) continue;
            createLabel(addr, p[2], true, SourceType.IMPORTED);
            labels++;
            if (p[1].equals("func")) {
                if (getInstructionAt(addr) == null) new DisassembleCommand(addr, null, true).applyTo(currentProgram, monitor);
                if (getFunctionAt(addr) == null && createFunction(addr, p[2]) != null) funcs++;
            }
        }
        println("ApplyMSSagaSymbols: " + labels + " labels, " + funcs + " functions created");
    }
}
