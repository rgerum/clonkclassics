import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.data.*;
import java.io.*;
public class ExportAll extends GhidraScript {
  public void run() throws Exception {
    String outDir = getScriptArgs()[0];
    DecompInterface d = new DecompInterface();
    d.openProgram(currentProgram);
    PrintWriter w = new PrintWriter(new FileWriter(outDir + "/decomp.c"));
    PrintWriter idx = new PrintWriter(new FileWriter(outDir + "/functions.txt"));
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      idx.println(f.getEntryPoint() + "\t" + f.getBody().getNumAddresses() + "\t" + f.getName());
      DecompileResults r = d.decompileFunction(f, 120, monitor);
      w.println("// ==== " + f.getEntryPoint() + " " + f.getName());
      if (r.decompileCompleted()) w.println(r.getDecompiledFunction().getC());
      else w.println("// decompile failed: " + r.getErrorMessage());
    }
    w.close(); idx.close();
    PrintWriter s = new PrintWriter(new FileWriter(outDir + "/strings.txt"));
    for (Data dt : currentProgram.getListing().getDefinedData(true))
      if (dt.hasStringValue()) s.println(dt.getAddress() + "\t" + dt.getDefaultValueRepresentation());
    s.close();
  }
}
