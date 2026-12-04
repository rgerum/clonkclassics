import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.lang.*;
import ghidra.program.model.symbol.*;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import java.io.*;
import java.math.BigInteger;
import java.nio.file.*;
public class ApplyPre extends GhidraScript {
  Address at(String s) { return currentProgram.getAddressFactory().getAddress(s); }
  public void run() throws Exception {
    String dir = getScriptArgs()[0];
    Memory mem = currentProgram.getMemory();
    Register ds = currentProgram.getRegister("DS");
    for (String seg : new String[]{"3200","3300"}) {
      byte[] b = Files.readAllBytes(Paths.get(dir, "ovl_" + seg + ".bin"));
      Address a = at(seg + ":0000");
      MemoryBlock blk = mem.createInitializedBlock("OVL_" + seg, a, new ByteArrayInputStream(b), b.length, monitor, false);
      blk.setExecute(true); blk.setRead(true); blk.setWrite(false);
      currentProgram.getProgramContext().setValue(ds, a, a.add(b.length - 1), BigInteger.valueOf(0x2729));
    }
    SymbolTable st = currentProgram.getSymbolTable();
    for (String line : Files.readAllLines(Paths.get(dir, "syms2.txt"))) {
      String[] p = line.split(" ", 3);
      Address a = at(p[0]);
      String name = p[1];
      String sig = p.length > 2 ? p[2].trim() : "";
      int seg = Integer.parseInt(p[0].substring(0,4),16);
      boolean code = seg != 0x2729 && mem.getBlock(a) != null;
      st.createLabel(a, name, SourceType.IMPORTED).setPrimary();
      if (code && !sig.isEmpty() || (code && (name.equals("main") || name.startsWith("stub_")))) {
        new DisassembleCommand(a, null, true).applyTo(currentProgram, monitor);
        Function f = getFunctionAt(a);
        if (f == null) f = createFunction(a, name);
        if (f != null) { f.setName(name, SourceType.IMPORTED); if (!sig.isEmpty()) f.setComment(sig); }
      }
      if (!sig.isEmpty()) setPlateComment(a, sig);
    }
  }
}
