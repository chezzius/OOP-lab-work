#ifndef CONFIGURED_RENDERER_H
#define CONFIGURED_RENDERER_H

#include "GameRenderer.h"
#include <utility>

template<typename Style>
class ConfiguredRenderer : public GameRenderer{
private:
    Style style_;

protected:
    RenderAppearance cell_appearance(RenderObject object) const override{
        return style_.appearance(object, get_view_mode(), GameRenderer::cell_appearance(object));
    }

public:
    explicit ConfiguredRenderer(Style style = Style()): style_(std::move(style)) {}
};

#endif
