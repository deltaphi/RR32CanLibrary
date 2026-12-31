#ifdef ARDUINO
#include <Arduino.h>
#endif

#include <cinttypes>

#include "RR32Can/StlAdapter.h"

#include <RR32CanEngineDb/LocoListConsumer.h>
#include "RR32Can_config.h"

namespace RR32Can {

const char* LocoListConsumer::kSectionNumEngines = "numloks";
const char* LocoListConsumer::kGenericValue = "wert";

void LocoListConsumer::consumeConfigData(BufferManager& section, BufferManager& key, BufferManager& value) {
#if (LOG_CONFIG_DATA_STREAM_LEVEL >= LOG_CONFIG_DATA_STREAM_LEVEL_EVENTS)
  printf("EngineBrowser::consumeConfigData(\"%s\", \"%s\", \"%s\")\n", section.data(), key.data(), value.data());
#endif

  if (section.strncmp(RR32Can::Filenames::kEngineNames)) {
    // Engine data
    LocomotiveShortInfo* freeEngine = findFirstFreeEntry();
    if (freeEngine == nullptr) {
      printf("No free Engine buffer found.\n");
      return;
    } else {
      printf("Storing Engine %s\n", value.data());
    }
    freeEngine->setName(value.data());  // TODO: Number is unused

  } else if (section.strncmp(kSectionNumEngines)) {
    // Overall engine count
    if (key.strncmp(kGenericValue)) {
      numEnginesKnownByMaster = value.asUint8();
    }  // else: unknown key

  } else {
    printf("Received config data for uninteresting section '%s'.\n", section.data());
  }
}

void LocoListConsumer::clearTable() {
  for (LocomotiveShortInfo& info : engineInfo) {
    info.reset();
  }
}

void LocoListConsumer::reset() {
  clearTable();
  numEnginesKnownByMaster = 0;
  streamComplete = false;
  streamOffset = 0;
}

void LocoListConsumer::printAll() const {
  printf("EngineBrowser: %" PRIu8 " total engines.\n", numEnginesKnownByMaster);
  for (const LocomotiveShortInfo& info : engineInfo) {
    info.print();
  }
}

}  // namespace RR32Can
