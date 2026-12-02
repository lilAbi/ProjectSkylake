#ifndef PROJECTSKYLAKE_CONTENT_SOURCE_H
#define PROJECTSKYLAKE_CONTENT_SOURCE_H

#include "catalog_data.h"
#include "game/core/results.h"

// Defines the loading boundary that supplies raw catalog data for catalog construction.
class IContentSource {
public:
    // Allows destruction through the base interface.
    virtual ~IContentSource() = default;
    // Loads definitions and content version data from the underlying source.
    [[nodiscard]] virtual Result<CatalogData> load() = 0;
};


#endif //PROJECTSKYLAKE_CONTENT_SOURCE_H
