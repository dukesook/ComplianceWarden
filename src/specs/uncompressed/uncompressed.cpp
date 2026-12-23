
#include "core/spec.h"
#include "utils/isobmff_derivations.h"

#include <cstring>

std::vector<uint32_t /*itemId*/> findImageItems(Box const &root, uint32_t fourcc);
std::vector<const Box *> findBoxesWithProperty(Box const &root, uint32_t itemId, uint32_t fourcc);
std::vector<const Box *> findBoxes(const Box &root, uint32_t fourcc);

static bool isUncompressed(Box const &root)
{
  if(!findBoxes(root, FOURCC("uncC")).empty())
    return true;

  if(!findBoxes(root, FOURCC("uncv")).empty())
    return true;

  for(Box const *infe : findBoxes(root, FOURCC("infe")))
    for(Symbol const &sym : infe->syms)
      if(sym.name && std::strcmp(sym.name, "item_type") == 0 && static_cast<uint32_t>(sym.value) == FOURCC("unci"))
        return true;

  return false;
}

static const SpecDesc specUncompressed = {
  "uncompressed",
  "ISO/IEC 23001-17:2024 - The Uncompressed Codec",
  { "isobmff" },
  { { "Uncompressed Image Items have the `uncC` property\n"
      "Each uncompressed image shall be associated with an UncompressedFrameConfigBox essential item property",
      [](Box const &root, IReport *out) {
        auto itemIds = findImageItems(root, FOURCC("unci"));
        for(auto &itemId : itemIds) {
          auto uncCBoxes = findBoxesWithProperty(root, itemId, FOURCC("uncC"));
          if(uncCBoxes.empty()) {
            out->error("Item #%u is of type unci, but is missing the 'uncC' item property", itemId);
          }
        }
      } }

  },
  isUncompressed,
};

static auto const registered = registerSpec(&specUncompressed);