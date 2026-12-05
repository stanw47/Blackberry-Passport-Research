// Dump verification/author/launch strings, xrefs, functions and decompiled C.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.util.*;

public class DumpVerify extends GhidraScript {
    public void run() throws Exception {
        String[] keys = {
            "verify", "manifest", "author", "development", "debug token",
            "signature", "authman", "capability", "launch_binary",
            "launching native", "insecure", "running secure",
            "Package-Author", "Application-Development-Mode",
            "check_author", "devmode", "bad signature", "test app",
            "registeredapps", "launch delegate", "cmd_template",
            "posix_spawn", "allow_android_launch", "pv_package"
        };
        Listing lst = currentProgram.getListing();
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        Set<Address> done = new HashSet<Address>();
        int strings = 0, xrefs = 0, funcs = 0;
        for (Data d : lst.getDefinedData(true)) {
            Object v = d.getValue();
            if (!(v instanceof String)) continue;
            String s = (String) v;
            boolean hit = false;
            String low = s.toLowerCase();
            for (String k : keys) if (low.contains(k.toLowerCase())) { hit = true; break; }
            if (!hit) continue;
            strings++;
            println("STRING " + d.getAddress() + " :: " + s.replace("\n", "\\n"));
            Reference[] refs = getReferencesTo(d.getAddress());
            for (Reference r : refs) {
                Address from = r.getFromAddress();
                Function f = getFunctionContaining(from);
                xrefs++;
                println("  XREF " + from + " func=" + (f == null ? "?" : f.getName() + "@" + f.getEntryPoint()));
                if (f != null && done.add(f.getEntryPoint())) {
                    funcs++;
                    DecompileResults dr = di.decompileFunction(f, 90, monitor);
                    if (dr != null && dr.decompileCompleted()) {
                        println("--- DECOMP " + f.getName() + "@" + f.getEntryPoint() + " ---");
                        println(dr.getDecompiledFunction().getC());
                    }
                }
            }
        }
        println("SUMMARY strings=" + strings + " xrefs=" + xrefs + " funcs=" + funcs);
        di.dispose();
    }
}
