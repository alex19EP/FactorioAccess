// Runs the DLL's resolve against a Mac build without a Mac: the Mac symbol table
// (native/tools/mac/table.py) and the executable's arm64 slice, read whole, through the Mac form of
// the symbol table. Usage: fa_mac_symbols_check <factorio.app/Contents/MacOS/factorio> <table>

#include "game.h"
#include "log.h"
#include "macho.h"
#include "symbols.h"

#include <cstdio>
#include <fstream>
#include <iterator>
#include <vector>

int main(int argc, char** argv) {
   if (argc != 3) {
      std::fputs("usage: fa_mac_symbols_check <mac factorio> <mac symbol table>\n", stderr);
      return 2;
   }
   std::ifstream in(argv[1], std::ios::binary);
   const std::vector<uint8_t> file{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
   const auto slice = fa::macho::arm64Slice(file);
   if (slice.empty()) {
      std::fprintf(stderr, "%s holds no arm64 Mach-O\n", argv[1]);
      return 1;
   }
   fa::pdb::SymbolTable symbols(slice.data(), slice.size(), argv[2]);
   fa::log::info("Mac build {}", symbols.uuid());
   const bool ok = fa::game::resolve(symbols);
   if (ok) fa::log::info("agui::Gui::logic at {:#x}", fa::game::layout.guiLogic);
   std::fputs(ok ? "OK\n" : "FAILED\n", stdout);
   return ok ? 0 : 1;
}
