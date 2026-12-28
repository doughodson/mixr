
#ifndef __mixr_ui_glut_IGlutDisplay_HPP__
#define __mixr_ui_glut_IGlutDisplay_HPP__

#include "mixr/graphics/Display.hpp"

namespace mixr {
namespace base { class Boolean; class Integer; class INumber; }
namespace glut {

//------------------------------------------------------------------------------
// Class: IGlutDisplay
//
// Description: Interface that manages the Display as a GLUT Window
//
// Notes:
//    1) All subdisplays (see our base class 'displays' slot) must also be
//    GlutDisplay objects and are created as GLUT subwindows.
//
//    2) The default event handler, onEscKey(), will call the shutdownNotification()
//    function and exit (main windows only).  Override the onEscKey() event
//    handler as required.
//
//    3) By default, the clear depth value (see graphics::Display slot 'clearDepth')
//    is not set, which is disables the GL_DEPTH_TEST and does the depth buffer
//    is not enabled.  To enabled the depth buffer and the depth test, set the
//    clear depth values using the 'clearDepth' slot.
//
//    4) The size and position of a subwindow is maintained as a ratio [ 0 .. 1 ] of
//    its main window.  These ratios are computed by createSubWindow() using the main
//    window and subwindow's viewport parameters (vpX, vpY, vpWidth and vpHeight).  They are
//    used whenever the main window is reshaped with subwindow reshaping (resizeSubwindows)
//    enabled.  They can be changed and the subwindow reshaped using reshapeSubWindow().
//
// Slots:
//    fullScreen        <Boolean>   ! Flag to set full screen mode  -- Main windows only -- (default: false)
//    idleSleepTime     <Integer>   ! Idle callback sleep time (MS) -- Main windows only -- (default: 40)
//    resizeSubwindows  <Boolean>   ! Resize our subwindows on a reshape (default: false)
//    pickWidth         <INumber>   ! Width of the pick area in screen coordinates(default: 10)
//    pickHeight        <INumber>   ! Height of the pick area in screen coordinates(default: 10)
//    accumBuff         <Boolean>   ! Enable the accumulation buffer (default: false)
//    stencilBuff       <Boolean>   ! Enable the stencil buffer (default: false)
//
// Events:
//    ESC_KEY     -- calls onEscKey() event handler; see note #2.
//
//------------------------------------------------------------------------------
class IGlutDisplay : public graphics::Display
{
   DECLARE_SUBCLASS(IGlutDisplay, graphics::Display)

public:
   IGlutDisplay();

   // Creates the window and returns the window ID (or -1 if failed)
   // Will also create any subdisplays (subwindows), as well
   virtual int createWindow();

   // Returns the window id (or -1 if not valid)
   int getWindowId() const;

   // Is this our window ID?
   bool isWindowId(const int id) const;

   // Is this window in 'full screen' mode?
   bool isFullScreen() const;

   // Is accumulation buffer enabled?
   bool isAccumBuff() const;

   // Is stencil buffer enabled?
   bool isStencilBuff() const;

   // Gets Width of the pick area in screen coordinates
   GLdouble getPickWidth() const;

   // Gets Height of the pick area in screen coordinates
   GLdouble getPickHeight() const;

   // Gets/sets the idle sleep time in milliseconds.  This is used by
   // the idle time callback, idleCB(), to release the CPU.
   int getIdleSleepTime() const;
   virtual bool setIdleSleepTime(const int ms);

   // Enable/disable resizing of our subwindows.
   virtual bool setResizeWindows(const bool flg);

   // Subwindow position [ x y ] within our main window as a ratio of its main window (see note #4)
   const base::Vec2d& getSubwindowPosition() const;

   // Subwindow size [ width height ] as a ratio of its main window (see note #4)
   const base::Vec2d& getSubwindowSize() const;

   void select() override;                       // Selects this display.
   void hide() override;
   void show() override;
   void swapBuffers() override;
   void reshapeIt(int w, int h) override;
   void mouseEvent(const int button, const int state, const int x, const int y) override;

   void reset() override;
   bool event(const int event, base::IObject* const obj = nullptr) override;

protected:
   // Creates a subwindow and returns the window ID (or -1 if failed)
   virtual int createSubWindow(const int mainWin);

   // Reshape subwindow
   virtual void reshapeSubWindow();

   // Reshape this subwindow using the subwindows position and size (see note #4)
   virtual bool reshapeSubWindow(const base::Vec2d& position, const base::Vec2d& size);

   virtual bool onEscKey();
   virtual void specialEvent(const int key);

   // Handle passive mouse motion events
   virtual void passiveMotionEvent(const int x, const int y);

   // Handle mouse motion events with either mouse key pressed
   virtual void mouseMotionEvent(const int x, const int y);

   static bool registerGlutDisplay(const int id, IGlutDisplay* const display);
   static bool unregisterGlutDisplay(const int id);
   static IGlutDisplay* findRegisteredGlutDisplay(const int id);
   static int findRegisteredWinId(const IGlutDisplay* dp);

   // pick/select stuff
   virtual IGraphic* pick(const int item = -1);
   void printSelectBuffer(const GLint hits, const GLuint sbuff[]);
   void clearSelectBuffer(GLuint sbuff[], const int size);
   virtual IGraphic* findSelected(const GLint hits, const GLuint sbuff[], const int item = 0);

private:
   static const int MAX_DISPLAYS{500};     // Maximum number of GlutDisplay classes
   static const float CLICK_TIME;

private:
   void initData();

   // GLUT callback functions
   static void drawFuncCB();
   static void reshapeItCB(int w, int h);
   static void idleCB();
   static void keyboardFuncCB(unsigned char key, int x, int y);
   static void specialFuncCB(int key, int x, int y);
   static void mouseFuncCB(int button, int state, int x, int y);
   static void passiveMotionFuncCB(int x, int y);
   static void motionFuncCB(int x, int y);
   static void entryFuncCB(int state);

   int winId {-1};                     // Window ID
   bool accumBuff {};                  // Accumulation buffer enabled
   bool stencilBuff {};                // Stencil buffer enabled
   GLdouble pickWidth {10.0};          // Width of the pick area
   GLdouble pickHeight {10.0};         // Height of the pick area
   bool okToResize {};                 // Ok to resize our subwindows (main windows only)

   // main window only data
   bool fullScreenFlg{};               // Full screen flag (main window only)
   int idleSleepTimeMS{};              // Idle callback sleep time (MS)

   // Subwindow only data
   int mainWinId {-1};                 // Main window ID (sub-window only)
   base::Vec2d swPosition;             // Our X and Y positions as a ratio [ 0 ... 1 ] of our main window
   base::Vec2d swSize;                 // Our width and height as a ratio [ 0 ... 1 ] of our main window

   // Registered GlutDisplay list
   static int idList[MAX_DISPLAYS];                    // List of window IDs
   static IGlutDisplay* displayList[MAX_DISPLAYS];     // Display List
   static int numGlutDisplays;                         // Number of GlutDisplays
   IGraphic* picked {};                                // our "picked graphic"

private:
   // slot table helper methods
   bool setSlotFullScreen(const base::Boolean* const);
   bool setSlotIdleSleepTime(const base::Integer* const);
   bool setSlotResizeWindows(const base::Boolean* const);
   bool setSlotPickWidth(const base::INumber* const);
   bool setSlotPickHeight(const base::INumber* const);
   bool setSlotAccumBuff(const base::Boolean* const);
   bool setSlotStencilBuff(const base::Boolean* const);
};

inline int IGlutDisplay::getWindowId() const                               { return winId;           }
inline bool IGlutDisplay::isWindowId(const int id) const                   { return id == winId;     }
inline bool IGlutDisplay::isFullScreen() const                             { return fullScreenFlg;   }
inline GLdouble IGlutDisplay::getPickWidth() const                         { return pickWidth;       }
inline GLdouble IGlutDisplay::getPickHeight() const                        { return pickHeight;      }
inline bool IGlutDisplay::isAccumBuff() const                              { return accumBuff;       }
inline bool IGlutDisplay::isStencilBuff() const                            { return stencilBuff;     }
inline int IGlutDisplay::getIdleSleepTime() const                          { return idleSleepTimeMS; }
inline const base::Vec2d& IGlutDisplay::getSubwindowPosition() const       { return swPosition;      }
inline const base::Vec2d& IGlutDisplay::getSubwindowSize() const           { return swSize;          }

}
}

#endif
