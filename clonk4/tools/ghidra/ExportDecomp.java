// Exports Ghidra's decompilation of every function in the current program.
// Writes <outdir>/<program>/functions/<addr>.c, plus index.tsv with one line
// per function: address, name, size, callees, and strings it references.
//@category Clonk4
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.address.*;
import ghidra.program.model.symbol.*;
import ghidra.program.model.data.StringDataInstance;
import java.io.*;
import java.util.*;

public class ExportDecomp extends GhidraScript {
	@Override
	public void run() throws Exception {
		String[] args = getScriptArgs();
		File out = new File(args[0], currentProgram.getName());
		File fdir = new File(out, "functions");
		fdir.mkdirs();
		DecompInterface di = new DecompInterface();
		DecompileOptions opts = new DecompileOptions();
		di.setOptions(opts);
		di.openProgram(currentProgram);
		Listing listing = currentProgram.getListing();
		ReferenceManager refs = currentProgram.getReferenceManager();
		try (PrintWriter idx = new PrintWriter(new FileWriter(new File(out, "index.tsv")))) {
			idx.println("address\tname\tsize\tcallees\tstrings\tcallers");
			for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
				if (monitor.isCancelled()) break;
				if (f.isThunk() || f.isExternal()) continue;
				String addr = f.getEntryPoint().toString();
				// Collect callees and referenced strings.
				TreeSet<String> callees = new TreeSet<>();
				for (Function c : f.getCalledFunctions(monitor)) callees.add(c.getName(true));
				TreeSet<String> callers = new TreeSet<>();
				for (Function c : f.getCallingFunctions(monitor)) callers.add(c.getName(true));
				LinkedHashSet<String> strs = new LinkedHashSet<>();
				for (Address a : f.getBody().getAddresses(true)) {
					for (Reference r : refs.getReferencesFrom(a)) {
						Data d = listing.getDataAt(r.getToAddress());
						if (d != null && d.hasStringValue()) {
							String s = String.valueOf(d.getValue());
							strs.add(s.replace("\t", "\\t").replace("\n", "\\n").replace("\r", "\\r"));
						}
					}
				}
				idx.println(addr + "\t" + f.getName(true) + "\t" + f.getBody().getNumAddresses() + "\t"
					+ String.join(",", callees) + "\t" + String.join(" | ", strs) + "\t" + String.join(",", callers));
				DecompileResults res = di.decompileFunction(f, 120, monitor);
				String code = res.decompileCompleted() ? res.getDecompiledFunction().getC()
					: "/* decompilation failed: " + res.getErrorMessage() + " */\n";
				try (PrintWriter w = new PrintWriter(new FileWriter(new File(fdir, addr + ".c")))) {
					w.println("// " + f.getName(true) + " @ " + addr);
					if (f.getComment() != null) w.println("// " + f.getComment().replace("\n", "\n// "));
					if (!callers.isEmpty()) w.println("// called by: " + String.join(", ", callers));
					if (!strs.isEmpty()) w.println("// strings: " + String.join(" | ", strs));
					w.print(code);
				}
			}
		}
		di.dispose();
		println("Exported to " + out);
	}
}
