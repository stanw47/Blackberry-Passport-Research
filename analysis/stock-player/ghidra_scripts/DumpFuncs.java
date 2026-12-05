// Decompile specific launcher functions by address.
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;

public class DumpFuncs extends GhidraScript {
    public void run() throws Exception {
        long[] addrs = {
            0x22528L, 0x21f3cL, 0x224dcL, 0x212c8L, 0x21584L,
            0x215bcL, 0x21ee0L, 0x2e528L, 0x2e1a4L, 0x2e698L,
            0x2e8c8L, 0x2e930L, 0x2bec0L, 0x2c05eL, 0x2c3e0L,
            0x2c3faL, 0x2c1ceL, 0x2c03cL, 0x2c85cL, 0x2dae4L,
            0x2493cL, 0x23cecL, 0x24246L, 0x242faL, 0x243e2L,
            0x1e938L, 0x1f19cL, 0x1f818L, 0x1f600L, 0x1f748L,
            0x257e4L, 0x24f18L, 0x24e30L, 0x2514cL, 0x2cd60L,
            0x2cf20L, 0x2e528L, 0x2e624L
        };
        DecompInterface di = new DecompInterface();
        di.openProgram(currentProgram);
        AddressFactory af = currentProgram.getAddressFactory();
        FunctionManager fm = currentProgram.getFunctionManager();
        for (long a : addrs) {
            Address addr = af.getDefaultAddressSpace().getAddress(a);
            Function f = fm.getFunctionContaining(addr);
            if (f == null) f = fm.getFunctionAt(addr);
            if (f == null) {
                println("NOFUNC " + Long.toHexString(a));
                continue;
            }
            println("===== FUNC " + f.getName() + "@" + f.getEntryPoint() + " request=" + Long.toHexString(a) + " =====");
            DecompileResults dr = di.decompileFunction(f, 120, monitor);
            if (dr != null && dr.decompileCompleted()) {
                println(dr.getDecompiledFunction().getC());
            } else {
                println("DECOMP FAILED");
            }
        }
        di.dispose();
    }
}
