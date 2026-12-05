// Decompile every function in the current program to a single C file.
// Usage: -postScript DecompileToFile.java <outfile> [maxFunctions]
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.listing.Function;
import java.io.PrintWriter;

public class DecompileToFile extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        String outPath = args[0];
        int max = args.length > 1 ? Integer.parseInt(args[1]) : 100000;

        DecompInterface ifc = new DecompInterface();
        ifc.toggleCCode(true);
        ifc.toggleSyntaxTree(false);
        ifc.openProgram(currentProgram);

        PrintWriter w = new PrintWriter(outPath, "UTF-8");
        w.println("/* decompiled from " + currentProgram.getName() + " */");
        int n = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (n >= max) break;
            if (f.isExternal() || f.isThunk() || f.isInline()) continue;
            DecompileResults r = ifc.decompileFunction(f, 90, monitor);
            if (r != null && r.decompileCompleted() && r.getDecompiledFunction() != null) {
                w.println("/* ==== " + f.getName() + " @ " + f.getEntryPoint()
                        + " size=" + f.getBody().getNumAddresses() + " ==== */");
                w.println(r.getDecompiledFunction().getC());
                n++;
            }
        }
        w.close();
        println("decompiled " + n + " functions -> " + outPath);
    }
}
