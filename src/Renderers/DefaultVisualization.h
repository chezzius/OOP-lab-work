#ifndef DEFAULT_VISUALIZATION_H
#define DEFAULT_VISUALIZATION_H

#include "VisualizationStyle.h"
#include "ViewMode.h"

class DefaultVisualization{
public:
    RenderAppearance appearance(RenderObject, ViewMode, const RenderAppearance& fallback) const {
        return fallback;
    }
};

#endif
