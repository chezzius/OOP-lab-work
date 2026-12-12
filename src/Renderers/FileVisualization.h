#ifndef FILE_VISUALIZATION_H
#define FILE_VISUALIZATION_H

#include "VisualizationStyle.h"
#include "ViewMode.h"
#include <map>
#include <string>

class FileVisualization{
private:
    std::map<RenderObject, RenderAppearance> appearances_;

public:
    explicit FileVisualization(const std::string& filename = "visualization.txt");
    RenderAppearance appearance(RenderObject object, ViewMode mode, const RenderAppearance& fallback) const;
};

#endif
