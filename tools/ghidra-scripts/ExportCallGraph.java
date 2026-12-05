// Export the call graph Ghidra recovered, including computed indirect targets.
// Usage: -postScript ExportCallGraph.java <outfile>
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import java.io.PrintWriter;

public class ExportCallGraph extends GhidraScript {
    @Override
    public void run() throws Exception {
        String out = getScriptArgs()[0];
        PrintWriter w = new PrintWriter(out, "UTF-8");
        w.println("caller\tcallee");
        int n = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (f.isExternal() || f.isThunk()) continue;
            for (Function c : f.getCalledFunctions(monitor)) {
                if (c.isExternal()) continue;
                w.println(f.getName() + "\t" + c.getName());
                n++;
            }
        }
        w.close();
        println("call edges: " + n + " -> " + out);
    }
}
