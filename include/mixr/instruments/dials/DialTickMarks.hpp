
#ifndef __mixr_instruments_DialTickMarks_HPP__
#define __mixr_instruments_DialTickMarks_HPP__

#include "mixr/instruments/dials/AnalogDial.hpp"

namespace mixr {
namespace base { class Integer; class INumber; }
namespace graphics { class IGraphic; }
namespace instruments {

//------------------------------------------------------------------------------
// Class: DialTickMarks
//
// Description: Handles tick marks for an analog dial, or any other general
// application.
//
// Input: UPDATE_INSTRUMENTS (from instruments)
// Public member functions:
//      setLength() - set the length of each tick mark (inches)
//      setQuantity() - # of tick marks
//      setTickGraphic() - if you want to use a complex graphic as a tick mark
//      this will override the setLength() function and will use a graphic to
//      draw.
//------------------------------------------------------------------------------
class DialTickMarks : public AnalogDial
{
    DECLARE_SUBCLASS(DialTickMarks, AnalogDial)

public:
    DialTickMarks();

    double getLength() const                     { return length; }
    int  getQuantity() const                     { return quantity; }
    graphics::IGraphic* getTickGraphic() const   { return myGraphic;  }

    virtual bool setLength(const double);
    virtual bool setQuantity(const int);
    virtual bool setTickGraphic(const graphics::IGraphic* const);

    void drawFunc() override;

private:
    double length{1.0};               // tick mark length (if not a graphic)
    int quantity{1};                  // how many tick marks will we have?
    graphics::IGraphic* myGraphic{};  // our graphic (if we choose to use on for a tick mark)

private:
    // slot table helper methods
    bool setSlotLength(const base::INumber* const);
    bool setSlotQuantity(const base::Integer* const);
    bool setSlotTickGraphic(const graphics::IGraphic* const);
};

}
}

#endif
