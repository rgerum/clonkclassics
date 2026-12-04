// Applies function names (and optional plate comments) from
// names/<program>.tsv: address<TAB>name[<TAB>comment]. Lines starting with #
// are ignored. Names may contain "::" (stored as a namespace path).
//@category Clonk4
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.*;
import java.io.*;
import java.nio.file.*;

public class ApplyNames extends GhidraScript {
	@Override
	public void run() throws Exception {
		File f = new File(getScriptArgs()[0], currentProgram.getName() + ".tsv");
		if (!f.exists()) { println("No names file " + f); return; }
		int n = 0;
		for (String line : Files.readAllLines(f.toPath())) {
			if (line.isBlank() || line.startsWith("#") || line.startsWith("address\t")) continue;
			String[] c = line.split("\t");
			Address a = toAddr(c[0]);
			Function fn = getFunctionAt(a);
			if (fn == null) fn = createFunction(a, null);
			if (fn == null) { println("No function at " + c[0]); continue; }
			String full = c[1];
			Namespace ns = currentProgram.getGlobalNamespace();
			String name = full;
			int i = full.lastIndexOf("::");
			if (i > 0) {
				ns = currentProgram.getSymbolTable().getOrCreateNameSpace(ns, full.substring(0, i), SourceType.USER_DEFINED);
				name = full.substring(i + 2);
			}
			// A library-ID label of the same name may already sit at the address
			// (e.g. "~CEdit" from Ghidra's function ID); drop it so the rename works.
			for (Symbol s : currentProgram.getSymbolTable().getSymbols(a)) {
				if (s.getSymbolType() != SymbolType.FUNCTION && s.getName().equals(name)) s.delete();
			}
			try {
				fn.setParentNamespace(ns);
				fn.setName(name, SourceType.USER_DEFINED);
			} catch (Exception e) {
				println("Cannot name " + c[0] + " " + full + ": " + e.getMessage());
				continue;
			}
			if (c.length > 2 && !c[2].isBlank()) fn.setComment(c[2]);
			n++;
		}
		println("Applied " + n + " names");
	}
}
