
#include "mixr/instruments/dials/DialPointer.hpp"

#include "mixr/base/qty/util/angle_utils.hpp"

namespace mixr {
namespace instruments {

IMPLEMENT_SUBCLASS(DialPointer, "DialPointer")
EMPTY_SLOTTABLE(DialPointer)
EMPTY_COPYDATA(DialPointer)
EMPTY_DELETEDATA(DialPointer)

DialPointer::DialPointer()
{
    STANDARD_CONSTRUCTOR()
}

void DialPointer::draw()
{
    double pointerPos = getInstValue();
    double startAngle = getStartAngle();
    lcSaveMatrix();
        lcRotate((-pointerPos - startAngle) * static_cast<double>(base::angle::D2RCC));
        graphics::IGraphic::draw();
    lcRestoreMatrix();
}

}
}
