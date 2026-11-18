#pragma once

// Reads a 64-bit Mach-O image's identity and symbol table: the game's own executable on the Mac, as
// dyld mapped it, or the file read whole (fa_mac_symbols_check). Portable C++, no SDK headers.

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

namespace fa::macho {

// The arm64 slice of a file read whole: the file itself when thin, or the slice of a universal
// binary. Empty when the file holds no arm64 Mach-O.
std::span<const uint8_t> arm64Slice(std::span<const uint8_t> file);

// A 64-bit Mach-O image. `mapped` says where its __LINKEDIT is: at its address plus the slide when
// dyld mapped it, at its file offset when the image is a file (or slice) read whole. `size` bounds
// every read of a file; a mapped image is trusted.
class Image {
public:
   Image(const uint8_t* header, size_t size, bool mapped);

   bool valid() const { return valid_; }

   // LC_UUID as 32 uppercase hex digits, as table.py writes it.
   const std::string& uuid() const { return uuid_; }

   // Where each name in `names` is (the run-time address when mapped, the vmaddr in a file), for the
   // defined symbols named exactly so, Mach-O's leading underscore included. A name defined more than
   // once goes to `duplicates` instead.
   std::unordered_map<std::string, uint64_t> find(std::span<const std::string> names,
                                                  std::vector<std::string>* duplicates) const;

private:
   const uint8_t* at(uint64_t fileOffset, uint64_t length) const;

   const uint8_t* header_;
   size_t size_;
   bool mapped_;
   bool valid_ = false;
   std::string uuid_;
   int64_t slide_ = 0;
   uint64_t linkeditVmaddr_ = 0, linkeditFileoff_ = 0;
   uint32_t symoff_ = 0, nsyms_ = 0, stroff_ = 0, strsize_ = 0;
};

} // namespace fa::macho
