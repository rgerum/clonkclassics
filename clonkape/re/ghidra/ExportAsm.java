import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
public class ExportAsm extends GhidraScript {
  public void run() throws Exception {
    PrintWriter w = new PrintWriter(new FileWriter(getScriptArgs()[0] + "/disasm.asm"));
    Listing l = currentProgram.getListing();
    for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
      w.println(";; ==== " + f.getEntryPoint() + " " + f.getName() + (f.getComment()!=null ? "  ; " + f.getComment() : ""));
      for (Instruction i : l.getInstructions(f.getBody(), true)) {
        String ref = "";
        for (Reference r : i.getReferencesFrom()) {
          Symbol s = currentProgram.getSymbolTable().getPrimarySymbol(r.getToAddress());
          if (s != null) ref += " ; -> " + s.getName();
        }
        w.println("  " + i.getAddress() + "  " + i.toString() + ref);
      }
    }
    w.close();
  }
}
