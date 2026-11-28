// Prints decompiled C for functions referencing given addresses, or for functions named/at given addresses.
// Args: tokens like  ref:0x3b38b8  fn:SYS_RgstDLL  at:0x106110   ; output file is first arg.
//@category MSSaga
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.address.*;
import java.io.*;
import java.util.*;

public class DecompileRefs extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        PrintWriter out = new PrintWriter(new FileWriter(args[0]));
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        LinkedHashSet<Function> fns = new LinkedHashSet<>();
        FunctionManager fm = currentProgram.getFunctionManager();
        for (int i = 1; i < args.length; i++) {
            String a = args[i];
            if (a.startsWith("ref:")) {
                Address t = toAddr(Long.decode(a.substring(4)));
                for (Reference r : getReferencesTo(t)) {
                    Function f = fm.getFunctionContaining(r.getFromAddress());
                    out.println("// ref to " + t + " from " + r.getFromAddress() + " in " + (f == null ? "?" : f.getName()));
                    if (f != null) fns.add(f);
                }
            } else if (a.startsWith("fn:")) {
                for (Function f : fm.getFunctions(true)) if (f.getName().equals(a.substring(3))) fns.add(f);
            } else if (a.startsWith("at:")) {
                Function f = fm.getFunctionContaining(toAddr(Long.decode(a.substring(3))));
                if (f != null) fns.add(f);
            }
        }
        for (Function f : fns) {
            DecompileResults r = di.decompileFunction(f, 120, monitor);
            out.println("\n// ===== " + f.getName() + " @ " + f.getEntryPoint());
            out.println(r.decompileCompleted() ? r.getDecompiledFunction().getC() : "// decompile failed: " + r.getErrorMessage());
        }
        out.close();
        println("DecompileRefs: " + fns.size() + " functions -> " + args[0]);
    }
}
