// The Mac form of the symbol table (symbols.h): answers from the table native/tools/mac/table.py
// writes, with functions found by their Mac symbol name in the executable's own symbol table.

#include "symbols.h"

#include "log.h"
#include "macho.h"

#include <format>
#include <fstream>
#include <sstream>

namespace fa::pdb {

SymbolTable::SymbolTable(const uint8_t* image, size_t size, const std::filesystem::path& tableFile) {
   const macho::Image exe(image, size, size == 0);
   if (!exe.valid()) {
      log::error("Cannot read the game executable's Mach-O header");
      return;
   }
   uuid_ = exe.uuid();
   std::ifstream in(tableFile);
   std::string line;
   if (!std::getline(in, line)) {
      log::error("No Mac symbol table at {}", tableFile.string());
      return;
   }
   // mac rules <n> builds <uuid> [<uuid> ...]
   std::istringstream header(line);
   std::string platform, rulesWord, buildsWord, build;
   int rules = 0;
   header >> platform >> rulesWord >> rules >> buildsWord;
   if (platform != "mac" || rulesWord != "rules" || buildsWord != "builds") {
      log::error("{} is not a Mac symbol table", tableFile.string());
      return;
   }
   if (rules != kResolverRules) {
      log::error("The Mac symbol table was made under lookup rules {}, this DLL uses {}", rules, kResolverRules);
      return;
   }
   bool listed = false;
   size_t builds = 0;
   while (header >> build) {
      ++builds;
      listed = listed || build == uuid_;
   }
   if (!listed) {
      log::error("This Factorio build ({}) is not among the {} the Mac symbol table covers", uuid_, builds);
      return;
   }

   std::map<std::string, std::string, std::less<>> names;  // decorated name to Mac symbol name
   while (std::getline(in, line)) {
      const auto tab = line.rfind('\t');
      if (tab == std::string::npos) continue;
      auto key = line.substr(0, tab), value = line.substr(tab + 1);
      if (key.starts_with("name "))
         names.emplace(key.substr(5), std::move(value));
      else
         cache_.emplace(std::move(key), std::stoull(value));
   }
   std::vector<std::string> symbols;
   for (const auto& [decorated, symbol] : names) symbols.push_back(symbol);
   std::vector<std::string> duplicates;
   const auto found = exe.find(symbols, &duplicates);
   for (const auto& name : duplicates) log::error("The executable defines {} more than once", name);
   for (const auto& [decorated, symbol] : names) {
      if (auto it = found.find(symbol); it != found.end())
         addresses_.emplace(decorated, static_cast<uintptr_t>(it->second));
   }
   log::info("Mac symbol table: {} layout entries, {} of {} functions found in build {}", cache_.size(),
             addresses_.size(), names.size(), uuid_);
}

SymbolTable::~SymbolTable() = default;

std::optional<uint64_t> SymbolTable::lookup(const std::string& key) {
   if (auto it = cache_.find(key); it != cache_.end()) return it->second;
   log::error("Not in the Mac symbol table: {}", key);
   return std::nullopt;
}

std::optional<uintptr_t> SymbolTable::address(std::string_view decoratedName) {
   if (auto it = addresses_.find(decoratedName); it != addresses_.end()) return it->second;
   log::error("Symbol not found: {}", decoratedName);
   return std::nullopt;
}

std::optional<uint32_t> SymbolTable::offset(std::string_view type, std::string_view path) {
   auto value = lookup(std::format("off {} {}", type, path));
   return value ? std::optional(static_cast<uint32_t>(*value)) : std::nullopt;
}

std::optional<uint32_t> SymbolTable::size(std::string_view type) {
   auto value = lookup(std::format("size {}", type));
   return value ? std::optional(static_cast<uint32_t>(*value)) : std::nullopt;
}

std::optional<int64_t> SymbolTable::enumValue(std::string_view type, std::string_view enumerator) {
   auto value = lookup(std::format("enum {} {}", type, enumerator));
   return value ? std::optional(static_cast<int64_t>(*value)) : std::nullopt;
}

std::optional<uint32_t> SymbolTable::virtualSlot(std::string_view type, std::string_view method) {
   auto value = lookup(std::format("vslot {} {}", type, method));
   return value ? std::optional(static_cast<uint32_t>(*value)) : std::nullopt;
}

void SymbolTable::finish() {}

} // namespace fa::pdb
