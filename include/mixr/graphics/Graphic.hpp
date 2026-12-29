#ifndef __mixr_graphics_Graphic_HPP__
#define __mixr_graphics_Graphic_HPP__

#include "mixr/graphics/IGraphic.hpp"

namespace mixr {
namespace graphics {

//------------------------------------------------------------------------------
// Class: Graphic
// Description: Concrete list class.
//
// Factory name: Graphic
//------------------------------------------------------------------------------
class Graphic final: public graphics::IGraphic
{
   DECLARE_SUBCLASS(Graphic, graphics::IGraphic)

public:
   Graphic();
};

}
}

#endif