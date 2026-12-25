#include "macho.h"

#include <cstring>
#include <format>
#include <string_view>
#include <unordered_set>

namespace fa::macho {

namespace {

constexpr uint32_t kMagic64 = 0xFEEDFACF;
constexpr uint32_t kFatMagic = 0xCAFEBABE;
constexpr uint32_t kCpuArm64 = 0x0100000C;
constexpr uint32_t kSegment64 = 0x19;
constexpr uint32_t kSymtab = 0x2;
constexpr uint32_t kUuid = 0x1B;
constexpr size_t kHeaderSize = 32;
constexpr size_t kNlistSize = 16;
constexpr uint8_t kStab = 0xE0, kTypeMask = 0x0E, kSect = 0x0E;

template <class T>
T read(const uint8_t* p) {
   T value;
   std::memcpy(&value, p, sizeof value);
   return value;
}

uint32_t readBigEndian(const uint8_t* p) {
   return uint32_t{p[0]} << 24 | uint32_t{p[1]} << 16 | uint32_t{p[2]} << 8 | p[3];
}

} // namespace

std::span<const uint8_t> arm64Slice(std::span<const uint8_t> file) {
   if (file.size() < kHeaderSize) return {};
   if (readBigEndian(file.data()) == kFatMagic) {
      const uint32_t count = readBigEndian(file.data() + 4);
      for (uint32_t i = 0; i < count && 8 + (i + 1) * 20 <= file.size(); ++i) {
         const uint8_t* arch = file.data() + 8 + i * 20;
         const uint32_t offset = readBigEndian(arch + 8), size = readBigEndian(arch + 12);
         if (readBigEndian(arch) == kCpuArm64 && uint64_t{offset} + size <= file.size())
            return file.subspan(offset, size);
      }
      return {};
   }
   if (read<uint32_t>(file.data()) == kMagic64 && read<uint32_t>(file.data() + 4) == kCpuArm64) return file;
   return {};
}

Image::Image(const uint8_t* header, size_t size, bool mapped) : header_(header), size_(size), mapped_(mapped) {
   if (!mapped && size < kHeaderSize) return;
   if (read<uint32_t>(header) != kMagic64) return;
   const uint32_t commands = read<uint32_t>(header + 16), commandBytes = read<uint32_t>(header + 20);
   if (!mapped && kHeaderSize + commandBytes > size) return;
   const uint8_t* command = header + kHeaderSize;
   const uint8_t* end = command + commandBytes;
   bool text = false, linkedit = false, symtab = false;
   for (uint32_t i = 0; i < commands && command + 8 <= end; ++i) {
      const uint32_t kind = read<uint32_t>(command), length = read<uint32_t>(command + 4);
      if (length < 8 || command + length > end) return;
      if (kind == kSegment64 && length >= 72) {
         const std::string_view name(reinterpret_cast<const char*>(command + 8),
                                     strnlen(reinterpret_cast<const char*>(command + 8), 16));
         if (name == "__TEXT") {
            // The header sits at the start of __TEXT, so where it is gives the slide.
            slide_ = static_cast<int64_t>(reinterpret_cast<uintptr_t>(header) - read<uint64_t>(command + 24));
            text = true;
         } else if (name == "__LINKEDIT") {
            linkeditVmaddr_ = read<uint64_t>(command + 24);
            linkeditFileoff_ = read<uint64_t>(command + 40);
            linkedit = true;
         }
      } else if (kind == kSymtab && length >= 24) {
         symoff_ = read<uint32_t>(command + 8);
         nsyms_ = read<uint32_t>(command + 12);
         stroff_ = read<uint32_t>(command + 16);
         strsize_ = read<uint32_t>(command + 20);
         symtab = true;
      } else if (kind == kUuid && length >= 24) {
         for (int b = 0; b < 16; ++b) uuid_ += std::format("{:02X}", command[8 + b]);
      }
      command += length;
   }
   valid_ = text && linkedit && symtab && !uuid_.empty() && at(symoff_, uint64_t{nsyms_} * kNlistSize) &&
            at(stroff_, strsize_);
}

const uint8_t* Image::at(uint64_t fileOffset, uint64_t length) const {
   if (!mapped_) return fileOffset + length <= size_ ? header_ + fileOffset : nullptr;
   if (fileOffset < linkeditFileoff_) return nullptr;
   return reinterpret_cast<const uint8_t*>(linkeditVmaddr_ + slide_ + (fileOffset - linkeditFileoff_));
}

std::unordered_map<std::string, uint64_t> Image::find(std::span<const std::string> names,
                                                      std::vector<std::string>* duplicates) const {
   std::unordered_map<std::string, uint64_t> found;
   if (!valid_) return found;
   const std::unordered_set<std::string_view> wanted(names.begin(), names.end());
   std::unordered_set<std::string_view> twice;
   const uint8_t* symbols = at(symoff_, uint64_t{nsyms_} * kNlistSize);
   const char* strings = reinterpret_cast<const char*>(at(stroff_, strsize_));
   for (uint32_t i = 0; i < nsyms_; ++i) {
      const uint8_t* symbol = symbols + size_t{i} * kNlistSize;
      const uint8_t type = symbol[4];
      if ((type & kStab) || (type & kTypeMask) != kSect) continue;
      const uint32_t name = read<uint32_t>(symbol);
      if (name >= strsize_) continue;
      const std::string_view text(strings + name, strnlen(strings + name, strsize_ - name));
      auto it = wanted.find(text);
      if (it == wanted.end()) continue;
      // In a file, a symbol's value is its vmaddr; mapped, it moved with the slide.
      const uint64_t value = read<uint64_t>(symbol + 8) + (mapped_ ? slide_ : 0);
      if (!found.emplace(std::string(text), value).second) twice.insert(*it);
   }
   for (auto name : twice) {
      found.erase(std::string(name));
      if (duplicates) duplicates->emplace_back(name);
   }
   return found;
}

} // namespace fa::macho
