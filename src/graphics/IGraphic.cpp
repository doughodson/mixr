
#include "mixr/graphics/IGraphic.hpp"
#include "mixr/graphics/Display.hpp"
#include "mixr/graphics/ColorRotary.hpp"
#include "mixr/graphics/Material.hpp"
#include "mixr/base/String.hpp"
#include "mixr/base/Pair.hpp"
#include "mixr/base/colors/Rgb.hpp"
#include "mixr/base/PairStream.hpp"

#include "mixr/base/numeric/Boolean.hpp"
#include "mixr/base/numeric/INumber.hpp"
#include "mixr/base/numeric/Integer.hpp"

#include "mixr/base/transformations/ITransform.hpp"

namespace mixr {
    namespace graphics {

        IMPLEMENT_SUBCLASS(IGraphic, "IGraphic")

            double IGraphic::fTimer{};
        GLuint IGraphic::autoSelName{ 0x00800000 };

        BEGIN_SLOTTABLE(IGraphic)
            "color",                //  1: color
            "linewidth",            //  2: linewidth
            "flashRate",            //  3: Flash rate (Hz)
            "transform",            //  4: Coordinate transformations
            "vertices",             //  5: Vertices (2D vectors)            (World coord)
            "normals",              //  6: Normals (3D vectors)
            "texCoord",             //  7: Texture Coordinates (2D vectors)
            "noDisplayList",        //  8: True to disable display list (default false)
            "subcomponentsFirst",   //  9: Draw component graphics first (default: draw own graphics first)
            "selectName",           // 10: GL Select Buffer name , make sure this is < 0x800000, (see glPushName())  (unsigned integer)
            "texture",              // 11: Texture name
            "scissorX",             // 12: Left edge of the scissor box     (World coord)
            "scissorY",             // 13: Bottom edge of the scissor box   (World coord)
            "scissorWidth",         // 14: How far over do we scissor       (World coord)
            "scissorHeight",        // 15: How far up do we scissor         (World coord)
            "stipple",              // 16: Line stippling flag - only used for line, lineloop, and circle when not filled.  It is put up here because of its commonality
            "stippleFactor",        // 17: Line stipple factor, specifies a multiplier for each bit in line stipple pattern
            "stipplePattern",       // 18: Specifies a 16 bit Line stipple pattern; range 0x0000 (0) .. 0xFFFF (65535)
            "visible",              // 19: Visibility flag
            "mask",                 // 20: Color Masking
            "material",             // 21: Sets the current material
            "translateLight",       // 22: Translate our current light to a new position (BEFORE DRAWING)
            END_SLOTTABLE(IGraphic)

        BEGIN_SLOT_MAP(IGraphic)
            ON_SLOT(1, setSlotColor, base::IColor)
            ON_SLOT(1, setSlotColor, base::Identifier)
            ON_SLOT(2, setSlotLineWidth, base::INumber)
            ON_SLOT(3, setSlotFlashRate, base::INumber)
            ON_SLOT(4, setSlotTransformList, base::PairStream)
            ON_SLOT(4, setSlotSingleTransform, base::ITransform)
            ON_SLOT(5, setSlotVertices, base::PairStream)
            ON_SLOT(6, setSlotNormals, base::PairStream)
            ON_SLOT(7, setSlotTexCoord, base::PairStream)
            ON_SLOT(8, setSlotNoDisplayList, base::Boolean)
            ON_SLOT(9, setSlotSubcomponentsFirst, base::Boolean)
            ON_SLOT(10, setSlotSelectName, base::INumber)
            ON_SLOT(11, setSlotTextureName, base::Identifier)
            ON_SLOT(12, setSlotScissorX, base::INumber)
            ON_SLOT(13, setSlotScissorY, base::INumber)
            ON_SLOT(14, setSlotScissorWidth, base::INumber)
            ON_SLOT(15, setSlotScissorHeight, base::INumber)
            ON_SLOT(16, setSlotStippling, base::Boolean)
            ON_SLOT(17, setSlotStippleFactor, base::Integer)
            ON_SLOT(18, setSlotStipplePattern, base::Integer)
            ON_SLOT(19, setSlotVisibility, base::Boolean)
            ON_SLOT(20, setSlotMask, base::Boolean)
            ON_SLOT(21, setMaterial, base::Identifier)
            ON_SLOT(21, setMaterial, graphics::Material)
            ON_SLOT(22, setSlotTranslateLight, base::PairStream)
        END_SLOT_MAP()

        BEGIN_EVENT_HANDLER(IGraphic)
            ON_EVENT_OBJ(SET_COLOR, setColor, base::IColor)       // Color given as a base::Color object (e.g., rgb)
            ON_EVENT_OBJ(SET_COLOR, setColor, base::Identifier)   // Color given as a string (e.g., "red")
            ON_EVENT_OBJ(SET_COLOR, setColor, base::INumber)       // Color given as a value (for a color rotary, e.g., 4 is the fourth color in the rotary list)
            ON_EVENT_OBJ(SET_MATERIAL, setMaterial, base::Identifier)
            ON_EVENT_OBJ(SET_MATERIAL, setMaterial, graphics::Material)
            ON_EVENT_OBJ(SET_TEXTURE, onSetTextureId, base::Integer)
            ON_EVENT_OBJ(SET_LINEWIDTH, onSetLineWidthEvent, base::INumber)
            ON_EVENT_OBJ(SET_FLASHRATE, onSetFlashRateEvent, base::INumber)
            ON_EVENT_OBJ(SET_VISIBILITY, onSetVisibilityEvent, base::Boolean)
            END_EVENT_HANDLER()

            IGraphic::IGraphic()
        {
            STANDARD_CONSTRUCTOR()

                initData();
        }

        void IGraphic::initData()
        {
            // No transforms
            m.makeIdentity();
            m1.makeIdentity();

            lightPos.set(0.0, 0.0, 1.0, 0.0);
        }

        void IGraphic::copyData(const IGraphic& org, const bool cc)
        {
            BaseClass::copyData(org);
            if (cc) initData();

            // Just reset our display (function getDisplay() should set it)
            displayPtr = nullptr;

            visible = org.visible;

            // copy color information
            if (org.colorName != nullptr) {
                // Color is a name from the color table
                setColor(org.colorName);
            }
            else {
                // Color only
                setColor(org.color);
            }

            // Post draw flag
            postDraw = org.postDraw;

            // copy linewidth
            linewidth = org.linewidth;

            // Copy select name
            selName = org.selName;

            // copy flash rate
            fRate = org.fRate;

            // Copy transform and matrix information
            if (transforms != nullptr) { transforms->unref(); transforms = nullptr; }
            if (org.transforms != nullptr) { transforms = org.transforms->clone(); }
            haveMatrix = org.haveMatrix;
            haveMatrix1 = org.haveMatrix1;
            m = org.m;
            m1 = org.m1;

            setVertices(org.vertices, org.nv);
            setNormals(org.norms, org.nn);
            setTextureCoord(org.texCoord, org.ntc);

            // Texture
            texture = 0;
            const base::Identifier* tname = org.texName;
            texName = const_cast<base::Identifier*>(static_cast<const base::Identifier*>(tname));

            // Scissor data
            scissorX = org.scissorX;
            scissorY = org.scissorY;
            scissorHeight = org.scissorHeight;
            scissorWidth = org.scissorWidth;

            setMaterial(org.materialName);
            setMaterial(org.materialObj);

            // display list
            noDisplayList = org.noDisplayList;  // Copy the flag ...
            dlist = 0;                          // but, we need to create our own list

            stipple = org.stipple;
            stippleFactor = org.stippleFactor;
            stipplePattern = org.stipplePattern;

            mask = org.mask;
            lightMoved = org.lightMoved;
        }

        //------------------------------------------------------------------------------
        // deleteData() -- delete this object's data
        //------------------------------------------------------------------------------
        void IGraphic::deleteData()
        {
            // Delete display lists
            if (dlist > 0) {
                glDeleteLists(dlist, 1);
            }
            dlist = 0;
            noDisplayList = false;

            // Delete list of transformations
            if (transforms != nullptr) transforms->unref();
            transforms = nullptr;
            haveMatrix = false;
            haveMatrix1 = false;
            m.makeIdentity();
            m1.makeIdentity();

            setVertices(nullptr, 0);
            setNormals(nullptr, 0);
            setTextureCoord(nullptr, 0);

            // delete color table name, but not the color
            if (colorName != nullptr) colorName->unref();
            colorName = nullptr;
            // delete the color if not from the color table (by colorName)
            if (color != nullptr) color->unref();
            color = nullptr;

            // Texture
            texture = 0;
            texName = nullptr;

            linewidth = 0.0f;
            fRate = 0.0;
            visible = true;
            selName = 0;
            postDraw = false;
            if (materialName != nullptr) {
                materialName->unref();
                materialName = nullptr;
            }
            if (materialObj != nullptr) {
                materialObj->unref();
                materialObj = nullptr;
            }

        }

        //------------------------------------------------------------------------------
        // findBySelectName() -- find one of our components by its GL Select (pick) name
        //                    (our children first then grandchildren)
        //------------------------------------------------------------------------------
        base::Pair* IGraphic::findBySelectName(const GLuint name)
        {
            base::Pair* q = nullptr;
            base::PairStream* subcomponents = getComponents();
            if (subcomponents != nullptr) {
                const base::IList::Item* item = subcomponents->getFirstItem();
                while (item != nullptr && q == nullptr) {
                    const auto p = const_cast<base::Pair*>(static_cast<const base::Pair*>(item->getValue()));
                    const auto gobj = dynamic_cast<IGraphic*>(p->object());
                    if (gobj != nullptr && gobj->getSelectName() == name) q = p;
                    item = item->getNext();
                }
                item = subcomponents->getFirstItem();
                while (item != nullptr && q == nullptr) {
                    const auto p = const_cast<base::Pair*>(static_cast<const base::Pair*>(item->getValue()));
                    const auto gobj = dynamic_cast<IGraphic*>(p->object());
                    if (gobj != nullptr) q = gobj->findBySelectName(name);
                    item = item->getNext();
                }
                subcomponents->unref();
                subcomponents = nullptr;
            }
            return q;
        }


        //------------------------------------------------------------------------------
        // flashTimer() --
        //------------------------------------------------------------------------------
        double IGraphic::flashTimer()
        {
            return fTimer;
        }

        double IGraphic::flashTimer(const double dt)
        {
            return (fTimer += dt);
        }


        //------------------------------------------------------------------------------
        // flashOn(), flashOff() -- flash control flip/flop
        //------------------------------------------------------------------------------
        bool IGraphic::flashOn() const
        {
            double hc = fRate * 2.0f;          // Half cycles per second
            double count = fTimer * hc;        // Number of half cycles since start
            return (static_cast<int>(count) & 0x1) != 0; // Flash is ON during odd half cycles
        }

        bool IGraphic::flashOff() const
        {
            return !flashOn();
        }


        //-----------------------------------------------------------------------------
        // getDisplay() -- Returns a pointer to our display
        //-----------------------------------------------------------------------------
        Display* IGraphic::getDisplay()
        {
            if (displayPtr == nullptr) {
                if (isClassType(typeid(Display))) {
                    // When we're a Display
                    displayPtr = static_cast<Display*>(this);
                }
                else {
                    // Otherwise, check our (grand) parent container
                    displayPtr = dynamic_cast<Display*>(findContainerByType(typeid(Display)));
                }

            }
            if (displayPtr == nullptr) throw new ExpInvalidDisplayPtr();
            return displayPtr;
        }

        //------------------------------------------------------------------------------
        // getStdLineWidth() - get the standard line width
        //------------------------------------------------------------------------------
        GLfloat IGraphic::getStdLineWidth()
        {
            return getDisplay()->getStdLineWidth();
        }

        //------------------------------------------------------------------------------
        // setTextureName() - sets the name of our texture on the fly
        //------------------------------------------------------------------------------
        bool IGraphic::setTextureName(const char* newName)
        {
            if (newName != nullptr) {
                if (texName == nullptr)
                    texName = new base::Identifier();
                texName->setStr(newName);
            }
            else {
                texName = nullptr;
            }
            texture = 0;
            return true;
        }

        //------------------------------------------------------------------------------
        // setupMaterial -- enable material and set it, depending on the type
        //------------------------------------------------------------------------------
        void IGraphic::setupMaterial()
        {
            Material* tempMat = materialObj;

            if (materialName != nullptr && getDisplay() != nullptr) tempMat = getDisplay()->getMaterial(materialName);

            if (tempMat != nullptr) {
                // enable a light
                glEnable(GL_LIGHTING);
                glEnable(GL_LIGHT0);
                glEnable(GL_NORMALIZE);
                // make sure we move our light, if we need to

                // now add all the materials we need

                // set our ambient color
                base::Vec4d amb = tempMat->getAmbientColor();
                GLfloat temp[4] = { static_cast<GLfloat>(amb.x()), static_cast<GLfloat>(amb.y()),
                                    static_cast<GLfloat>(amb.z()), static_cast<GLfloat>(amb.w()) };
                glMaterialfv(GL_FRONT, GL_AMBIENT, temp);

                base::Vec4d dif = tempMat->getDiffuseColor();
                // now set the diffuse color
                temp[0] = static_cast<GLfloat>(dif.x());
                temp[1] = static_cast<GLfloat>(dif.y());
                temp[2] = static_cast<GLfloat>(dif.z());
                temp[3] = static_cast<GLfloat>(dif.w());
                glMaterialfv(GL_FRONT, GL_DIFFUSE, temp);

                // now emissive
                base::Vec4d emis = tempMat->getEmissiveColor();
                temp[0] = static_cast<GLfloat>(emis.x());
                temp[1] = static_cast<GLfloat>(emis.y());
                temp[2] = static_cast<GLfloat>(emis.z());
                temp[3] = static_cast<GLfloat>(emis.w());
                glMaterialfv(GL_FRONT, GL_EMISSION, temp);

                // now specular
                base::Vec4d spec = tempMat->getSpecularColor();
                temp[0] = static_cast<GLfloat>(spec.x());
                temp[1] = static_cast<GLfloat>(spec.y());
                temp[2] = static_cast<GLfloat>(spec.z());
                temp[3] = static_cast<GLfloat>(spec.w());
                glMaterialfv(GL_FRONT, GL_SPECULAR, temp);

                // now shininess
                GLfloat tempShine = static_cast<GLfloat>(tempMat->getShininess());
                glMaterialf(GL_FRONT, GL_SHININESS, tempShine);
            }
        }


        //------------------------------------------------------------------------------
        // draw -- draw this object and its children
        //------------------------------------------------------------------------------
        void IGraphic::draw()
        {
            Display* display{ getDisplay() };

            // Flashing: return if flashing and the flash flip/flop is OFF
            if (isFlashing() && flashOff()) return;

            // When this object is visible ...
            if (!isVisible()) return;

            // do any required translations, rotations, and/or scaling
            if (matrixIsActive()) {
                glPushMatrix();
                lcMultMatrix(m.ptr());
            }

            // if we have a color and no material, switch to that color
            bool setOldColor{};
            base::Vec4d ocolor;
            if (materialName == nullptr && materialObj == nullptr) {
                if (colorName != nullptr) {
                    setOldColor = true;
                    ocolor = display->getCurrentColor();
                    display->setColor((*colorName).c_str());
                }
                else if (color != nullptr) {
                    setOldColor = true;
                    ocolor = display->getCurrentColor();
                    const auto p = static_cast<const base::Vec4d*>(*color);
                    display->setColor(*p);
                }
            }

            bool haveMaterial{};
            GLfloat oldPos[4]{};
            if (lightMoved) {
                GLfloat temp[4] = { static_cast<GLfloat>(lightPos.x()), static_cast<GLfloat>(lightPos.y()),
                                    static_cast<GLfloat>(lightPos.z()), static_cast<GLfloat>(lightPos.w()) };
                // get our old position first
                glGetLightfv(GL_LIGHT0, GL_POSITION, oldPos);
                glLightfv(GL_LIGHT0, GL_POSITION, temp);
            }

            // if we have a material, switch to it
            if (materialName != nullptr || materialObj != nullptr) {
                haveMaterial = true;
                setupMaterial();
            }

            // Find our texture, if we have one
            if (texName != nullptr && texture == 0) {
                texture = display->getTextureByName(texName);
                if (texture == 0) {
                    // If zero(0) was returned, the texture wasn't found
                    // So forget about it.
                    texName = nullptr;
                }
            }

            if (texture != 0) {
                // we have a valid texture, enabled texturing and bind our texture.
                glEnable(GL_TEXTURE_2D);
                glBindTexture(GL_TEXTURE_2D, texture);
                // default to GL_DECAL
                glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);
            }

            // set line width
            GLfloat olw{};
            if (linewidth > 0.0f) {
                GLfloat nlw{ linewidth * (display->getStdLineWidth()) };
                olw = display->setLinewidth(nlw);
            }

            // set line stipple
            if (stipple) {
                glEnable(GL_LINE_STIPPLE);
                if (stippleFactor > 0 && stippleFactor <= 256) glLineStipple(stippleFactor, stipplePattern);
            }
            else glDisable(GL_LINE_STIPPLE);

            // push our "select" name
            if (getSelectName() > 0) glPushName(getSelectName());

            // setup optional scissor box
            if (haveScissorBoxHave()) {
                display->setScissor(scissorX, (scissorX + scissorWidth), scissorY, (scissorY + scissorHeight));
            }
            // if we are masking, turn off our color mask
            if (mask) glColorMask(0, 0, 0, 1);

            // Predraw our graphics before our components (children) graphics
            if (!postDraw) {
                if (dlist > 0)
                    glCallList(dlist);
                else
                    drawFunc();
            }

            // Draw my children
            base::PairStream* subcomponents{ getComponents() };
            if (subcomponents != nullptr) {
                IComponent* s{ getSelectedComponent() };
                if (s != nullptr) {
                    // When we've selected only one
                    const auto selected0 = dynamic_cast<IGraphic*>(s);
                    if (selected0 != nullptr) {
                        selected0->draw();
                    }
                }
                else {
                    // When we should draw them all
                    base::IList::Item* item{ subcomponents->getFirstItem() };
                    while (item != nullptr) {
                        const auto pair = static_cast<base::Pair*>(item->getValue());
                        const auto obj = dynamic_cast<IGraphic*>(pair->object());
                        if (obj != nullptr) obj->draw();
                        item = item->getNext();
                    }
                }
                subcomponents->unref();
                subcomponents = nullptr;
            }

            // Postdraw our graphics after our components (children) graphics
            if (postDraw) {
                if (dlist > 0)
                    glCallList(dlist);
                else
                    drawFunc();
            }

            // undo any changes we made
            if (haveScissorBoxHave()) display->clearScissor();
            if (getSelectName() > 0) glPopName();
            if (linewidth > 0.0f) display->setLinewidth(olw);
            if (setOldColor) display->setColor(ocolor);
            if (texture != 0) glDisable(GL_TEXTURE_2D);
            if (matrixIsActive()) glPopMatrix();
            if (mask) glColorMask(1, 1, 1, 1);
            if (haveMaterial) {
                // if our light moved, move it back when we are finished
                if (lightMoved) glLightfv(GL_LIGHT0, GL_POSITION, oldPos);
                glDisable(GL_LIGHTING);
                glDisable(GL_LIGHT0);
                glDisable(GL_NORMALIZE);
            }
        }

        //------------------------------------------------------------------------------
        // drawFunc -- function to do the actual OpenGL drawing
        //------------------------------------------------------------------------------
        void IGraphic::drawFunc()
        {}


        //------------------------------------------------------------------------------
        // Set Functions
        //------------------------------------------------------------------------------
        bool IGraphic::setFlashRate(const double r)
        {
            if (r >= 0.0) {
                fRate = r;
                return true;
            }
            else return false;
        }

        bool IGraphic::setSelectName(const GLuint v)
        {
            selName = v;
            return true;
        }

        bool IGraphic::setLineWidth(const GLfloat v)
        {
            linewidth = v;
            return true;
        }

        bool IGraphic::setVisibility(const bool v)
        {
            visible = v;
            return true;
        }

        bool IGraphic::setScissorX(const double newX)
        {
            scissorX = newX;
            return true;
        }

        bool IGraphic::setScissorWidth(const double newWidth)
        {
            scissorWidth = newWidth;
            return true;
        }

        bool IGraphic::setScissorY(const double newY)
        {
            scissorY = newY;
            return true;
        }

        bool IGraphic::setScissorHeight(const double newHeight)
        {
            scissorHeight = newHeight;
            return true;
        }

        bool IGraphic::setDisplayList(const GLuint v)
        {
            dlist = v;
            return true;
        }

        bool IGraphic::setDisableDisplayList(const bool flg)
        {
            noDisplayList = flg;
            return true;
        }

        //------------------------------------------------------------------------------
        // cursor() -- Returns true if text cursor should be seen within this
        //             object and the position of the cursor.
        //------------------------------------------------------------------------------
        bool IGraphic::cursor(int* ln, int* cp) const
        {
            *ln = 0;
            *cp = 0;
            return false;
        }


        //------------------------------------------------------------------------------
        // setupMatrix() -- setup the transformation matrix based on the list of
        //                  transforms.
        //------------------------------------------------------------------------------
        void IGraphic::setupMatrix()
        {
            // Start out with an identity matrix
            m.makeIdentity();
            haveMatrix = false;

            // Modify the matrix with all our transformations.
            if (transforms != nullptr) {
                const base::IList::Item* item{ transforms->getFirstItem() };
                while (item != nullptr) {
                    const auto p = const_cast<base::Pair*>(static_cast<const base::Pair*>(item->getValue()));
                    const auto t = dynamic_cast<base::ITransform*>(p->object());
                    if (t != nullptr) {
                        m.preMult(static_cast<const base::Matrixd>(*t));
                        haveMatrix = true;
                    }
                    item = item->getNext();
                }
            }
        }

        //------------------------------------------------------------------------------
        // setColor() -- set this object's color (using an base::IColor)
        //------------------------------------------------------------------------------
        bool IGraphic::setColor(const base::IColor* cobj)
        {
            // Unref old colors
            if (color != nullptr) { color->unref(); color = nullptr; }
            if (colorName != nullptr) { colorName->unref(); colorName = nullptr; }

            if (cobj != nullptr) {
                // When we're being passed a color ...
                color = cobj->clone();
            }

            return true;
        }

        //------------------------------------------------------------------------------
        // setColor() -- set this object's color (using an base::Identifier)
        //------------------------------------------------------------------------------
        bool IGraphic::setColor(const base::Identifier* cnobj)
        {
            // Unref old colors
            if (color != nullptr) { color->unref(); color = nullptr; }
            if (colorName != nullptr) { colorName->unref(); colorName = nullptr; }

            if (cnobj != nullptr) {
                // When we're being passed a name of a color from the color table ...
                colorName = cnobj->clone();
            }
            return true;
        }

        //------------------------------------------------------------------------------
        // setColor() -- set this object's color (using an base::INumber)
        // This is used with a color rotary
        //------------------------------------------------------------------------------
        bool IGraphic::setColor(const base::INumber* const cnobj)
        {
            // Unref our color name (if we have one)
            if (colorName != nullptr) { colorName->unref(); colorName = nullptr; }

            // we have to have a color rotary to do this
            const auto cr = dynamic_cast<ColorRotary*>(color);
            if (cr != nullptr && cnobj != nullptr) {
                cr->determineColor(cnobj->asDouble());
            }

            return true;
        }

        //------------------------------------------------------------------------------
        // Event handlers
        //------------------------------------------------------------------------------

        // handle the SET_TEXTURE event
        bool IGraphic::onSetTextureId(const base::Integer* const msg)
        {
            bool ok{};
            if (msg != nullptr) {
                const int v{ msg->asInt() };
                if (v >= 0) {
                    ok = setTexture(static_cast<GLuint>(v));
                }
            }
            return ok;
        }

        // onSetLineWidthEvent -- handle the SET_LINEWIDTH event
        bool IGraphic::onSetLineWidthEvent(const base::INumber* const msg)
        {
            return setSlotLineWidth(msg);
        }

        // onSetFlashRateEvent -- handle the SET_FLASHRATE event
        bool IGraphic::onSetFlashRateEvent(const base::INumber* const msg)
        {
            return setSlotFlashRate(msg);
        }

        // onSetVisibilityEvent -- handle the SET_VISIBILITY event
        bool IGraphic::onSetVisibilityEvent(const base::Boolean* const msg)
        {
            bool ok{};
            if (msg != nullptr) {
                ok = setVisibility(msg->asBool());
            }
            return ok;

        }


        //------------------------------------------------------------------------------
        // clipLine2D() -- General purpose 2D line clipping function
        //    Clips the line defined by two endpoints (ep1 and ep2) against a 2D clip box.
        //    Returns true if all or part of the original line is within the clip box.
        //    Returns false if the original line is outside of the clip box, and therefore
        //    the endpoints are not changed.
        //------------------------------------------------------------------------------
        bool IGraphic::clipLine2D(
            base::Vec2d* ep1,     // Line endpoint #1
            base::Vec2d* ep2,     // Line endpoint #2
            const double minX,    // Clip box min X value
            const double maxX,    // Clip box max X value
            const double minY,    // Clip box min Y value
            const double maxY)    // Clip box max Y value
        {
            double x1{ ep1->_v[0] };
            double y1{ ep1->_v[1] };
            double x2{ ep2->_v[0] };
            double y2{ ep2->_v[1] };

            bool accept{};
            bool reject{};

            while (!(accept || reject)) {

                // Check end points against the limits
                bool o1_1 = y1 > maxY;
                bool o1_2 = y1 < minY;
                bool o1_3 = x1 > maxX;
                bool o1_4 = x1 < minX;
                bool o2_1 = y2 > maxY;
                bool o2_2 = y2 < minY;
                bool o2_3 = x2 > maxX;
                bool o2_4 = x2 < minX;

                // When both end-points of the line segment are outside on the same edge,
                // then the line segment is rejected (outside the box)
                if ((o1_1 && o2_1) || (o1_2 && o2_2) || (o1_3 && o2_3) || (o1_4 && o2_4))
                    reject = true;
                else
                    reject = false;


                if (!reject) {
                    // When not rejected ...

                    // If both end-points oof the line segment are within the box, then
                    // we can accept this line sigment.
                    if (o1_1 || o1_2 || o1_3 || o1_4 || o2_1 || o2_2 || o2_3 || o2_4)
                        accept = false;
                    else
                        accept = true;


                    if (!accept) {
                        // When not rejected or accepted (i.e., one end-point is inside box
                        // and the other is outside the box), we clip ...

                        // We're going to clip off end-point #1, and we'll swap the
                        // end-points to make sure that #1 is the one being clipped.
                        if (!(o1_1 || o1_2 || o1_3 || o1_4)) {
                            double tx = x1;
                            double ty = y1;
                            x1 = x2;
                            y1 = y2;
                            x2 = tx;
                            y2 = ty;

                            bool to = o1_1;
                            o1_1 = o2_1;
                            o2_1 = to;

                            to = o1_2;
                            o1_2 = o2_2;
                            o2_2 = to;

                            to = o1_3;
                            o1_3 = o2_3;
                            o2_3 = to;

                            to = o1_4;
                            o1_4 = o2_4;
                            o2_4 = to;
                        }

                        if (o1_1) {
                            // Clip against the max Y (top)
                            x1 = x1 + (x2 - x1) * (maxY - y1) / (y2 - y1);
                            y1 = maxY;
                        }
                        else if (o1_2) {
                            // Clip against the min Y (bottom)
                            x1 = x1 + (x2 - x1) * (minY - y1) / (y2 - y1);
                            y1 = minY;
                        }
                        else if (o1_3) {
                            // Clip against the max X (right)
                            y1 = y1 + (y2 - y1) * (maxX - x1) / (x2 - x1);
                            x1 = maxX;
                        }
                        else if (o1_4) {
                            // Clip against the min X (left)
                            y1 = y1 + (y2 - y1) * (minX - x1) / (x2 - x1);
                            x1 = minX;
                        }
                    }
                }
            }

            if (accept) {
                ep1->_v[0] = x1;
                ep1->_v[1] = y1;
                ep2->_v[0] = x2;
                ep2->_v[1] = y2;
            }

            return accept;
        }

        //------------------------------------------------------------------------------
        // Sets the vertices
        //------------------------------------------------------------------------------
        bool IGraphic::setVertices(const base::Vec3d* const v, const unsigned int n)
        {
            // Delete any old vertices
            if (vertices != nullptr) {
                delete[] vertices;
                vertices = nullptr;
                nv = 0;
            }

            // Copy vertices
            if (n > 0 && v != nullptr) {
                nv = n;
                vertices = new base::Vec3d[nv];
                for (unsigned int i = 0; i < nv; i++) {
                    vertices[i] = v[i];
                }
            }
            return true;
        }

        //------------------------------------------------------------------------------
        // Sets the normals
        //------------------------------------------------------------------------------
        bool IGraphic::setNormals(const base::Vec3d* const v, const unsigned int n)
        {
            // Delete any old vertices
            if (norms != nullptr) {
                delete[] norms;
                norms = nullptr;
                nn = 0;
            }

            // Copy vertices
            if (n > 0 && v != nullptr) {
                nn = n;
                norms = new base::Vec3d[nn];
                for (unsigned int i = 0; i < nn; i++) {
                    norms[i] = v[i];
                }
            }
            return true;
        }

        //------------------------------------------------------------------------------
        // Sets the texture coordinates
        //------------------------------------------------------------------------------
        bool IGraphic::setTextureCoord(const base::Vec2d* const v, const unsigned int n)
        {
            // Delete any old texture coordinates
            if (texCoord != nullptr) {
                delete[] texCoord;
                texCoord = nullptr;
                ntc = 0;
            }

            // Copy texture coordinates
            if (n > 0 && v != nullptr) {
                ntc = n;
                texCoord = new base::Vec2d[ntc];
                for (unsigned int i = 0; i < ntc; i++) {
                    texCoord[i] = v[i];
                }
            }
            return true;
        }

        //------------------------------------------------------------------------------
        // this is for creating your own texture... make sure you create a texture before
        // you call this function!
        //------------------------------------------------------------------------------
        bool IGraphic::setTexture(const GLuint newTex)
        {
            texture = newTex;
            return true;
        }

        bool IGraphic::setLightPosition(const double x, const double y, const double z, const double w)
        {
            lightPos.set(x, y, z, w);
            lightMoved = true;
            return true;
        }

        bool IGraphic::setLightPosition(base::Vec4d& newPos)
        {
            lightPos = newPos;
            return true;
        }

        //------------------------------------------------------------------------------
        // setMaterial() -- sets our material (by name)
        //------------------------------------------------------------------------------
        bool IGraphic::setMaterial(const base::Identifier* const x)
        {
            // Unref old materials
            if (materialObj != nullptr) { materialObj->unref(); materialObj = nullptr; }
            if (materialName != nullptr) { materialName->unref(); materialName = nullptr; }

            if (x != nullptr) {
                // When we're being passed a name of a material from the material table...
                materialName = x->clone();
            }
            return true;
        }

        //------------------------------------------------------------------------------
        // setMaterial() -- sets our material (by material object)
        //------------------------------------------------------------------------------
        bool IGraphic::setMaterial(const graphics::Material* const x)
        {
            // Unref old material
            if (materialObj != nullptr) { materialObj->unref(); materialObj = nullptr; }
            if (materialName != nullptr) { materialName->unref(); materialName = nullptr; }

            if (x != nullptr) {
                // When we're being passed a material ...
                materialObj = x->clone();
            }

            return true;
        }

        // setStippling() - set the stippling value
        bool IGraphic::setStippling(const bool x)
        {
            stipple = x;
            return true;
        }

        // setStippleFactor() - set the stipple factor value
        bool IGraphic::setStippleFactor(const GLuint x)
        {
            stippleFactor = x;
            return true;
        }

        // setStipplePattern() - set the stipple pattern value
        bool IGraphic::setStipplePattern(const GLushort x)
        {
            stipplePattern = x;
            return true;
        }

        //------------------------------------------------------------------------------
        // processComponets() -- process our components; make sure the are all of
        // type Graphic (or derived); tell them that we are their container
        //------------------------------------------------------------------------------
        void IGraphic::processComponents(
            base::PairStream* const list,
            const std::type_info&,
            base::Pair* const add,
            base::IComponent* const remove
        )
        {
            base::IComponent::processComponents(list, typeid(IGraphic), add, remove);
        }

        //------------------------------------------------------------------------------
        // Slot Functions
        //------------------------------------------------------------------------------

        // setSlotTransformList() -- set the list of transformations
        bool IGraphic::setSlotTransformList(base::PairStream* list)
        {
            bool ok = true;
            if (transforms != nullptr) transforms->unref();
            transforms = list;
            if (transforms != nullptr) {
                transforms->ref();
                base::IList::Item* item = transforms->getFirstItem();
                while (item != nullptr) {
                    const auto pair = static_cast<base::Pair*>(item->getValue());
                    const auto ip = dynamic_cast<base::ITransform*>(pair->object());
                    if (ip == nullptr) {
                        // It's not a base::Transform!!!
                        if (isMessageEnabled(MSG_WARNING)) {
                            std::cerr << "Graphic::setSlotTransformList: a member of the list is not a base::Transform!" << std::endl;
                        }
                        ok = false;
                    }
                    item = item->getNext();
                }
            }
            setupMatrix();

            return ok;
        }

        // setSlotSingleTransform() -- makes a list out of a single base::Transform
        bool IGraphic::setSlotSingleTransform(base::ITransform* const sobj)
        {
            const auto list = new base::PairStream();
            const auto pair = new base::Pair("1", sobj);
            list->put(pair);
            bool ok = setSlotTransformList(list);
            pair->unref();
            list->unref();
            return ok;
        }

        // setSlotTranslateLight() -- tell us where to translate our light
        bool IGraphic::setSlotTranslateLight(base::PairStream* const x)
        {
            double temp[4]{ 0.0, 0.0, 1.0, 0.0 };
            base::IList::Item* item{ x->getFirstItem() };
            int count{};
            while (item != nullptr && count < 4) {
                const auto pair{ static_cast<base::Pair*>(item->getValue()) };
                if (pair != nullptr) {
                    const auto num{ dynamic_cast<base::INumber*>(pair->object()) };
                    if (num != nullptr) {
                        temp[count++] = num->asDouble();
                    }
                }
                item = item->getNext();
            }
            // W value is always 0
            temp[3] = 0;
            setLightPosition(temp[0], temp[1], temp[2], temp[3]);

            return true;
        }

        bool IGraphic::setSlotColor(const base::IColor* const color)
        {
            return setColor(color);
        }

        bool IGraphic::setSlotColor(const base::Identifier* const color)
        {
            return setColor(color);
        }

        // setSlotLineWidth -- set this object's line width
        bool IGraphic::setSlotLineWidth(const base::INumber* const x)
        {
            return setLineWidth(static_cast<const GLfloat>(x->asDouble()));
        }

        // setSlotFlashRate -- set this object's flash rate
        bool IGraphic::setSlotFlashRate(const base::INumber* const x)
        {
            return setFlashRate(x->asDouble());
        }

        // setSlotNoDisplayList() --  True to disable display list (default false)
        bool IGraphic::setSlotNoDisplayList(const base::Boolean* const x)
        {
            return setDisableDisplayList(x->asBool());
        }

        //  setSlotSubcomponentsFirst() --  Draw component graphics first (default: draw own graphics first)
        bool IGraphic::setSlotSubcomponentsFirst(const base::Boolean* const x)
        {
            postDraw = x->asBool();
            return true;
        }

        // setSlotSelectName() -- GL Select Buffer name (e.g., glPushName())  (unsigned integer)
        bool IGraphic::setSlotSelectName(const base::INumber* const x)
        {
            return setSelectName(static_cast<GLuint>(x->asInt()));
        }

        // setSlotScissorX() - sets our x point for scissoring
        bool IGraphic::setSlotScissorX(const base::INumber* const x)
        {
            return setScissorX(x->asDouble());
        }

        // setSlotScissorWidth() - sets how far out we are going to scissor horizontally
        bool IGraphic::setSlotScissorWidth(const base::INumber* const x)
        {
            return setScissorWidth(x->asDouble());
        }

        // setSlotScissorY() - sets our y point for scissoring
        bool IGraphic::setSlotScissorY(const base::INumber* const x)
        {
            return setScissorY(x->asDouble());
        }

        // setSlotScissorHeight() - sets how far out we are going to scissor vertically
        bool IGraphic::setSlotScissorHeight(const base::INumber* const x)
        {
            return setScissorHeight(x->asDouble());
        }

        // setSlotStippling() - sets our stipple boolean value
        bool IGraphic::setSlotStippling(const base::Boolean* const x)
        {
            return setStippling(x->asBool());
        }

        // setSlotStippleFactor() - sets our stipple factor integer value
        bool IGraphic::setSlotStippleFactor(const base::Integer* const x)
        {
            return setStippleFactor(static_cast<GLuint>(x->asInt()));
        }

        // setSlotStipplePattern() - sets our stipple pattern integer value
        bool IGraphic::setSlotStipplePattern(const base::Integer* const x)
        {
            bool ok{};
            int v{ x->asInt() };
            if (v >= 0 && v <= 0xffff) {
                ok = setStipplePattern(static_cast<GLushort>(v));
            }
            else {
                std::cerr << "Graphic::setSlotStipplePattern() - invalid value: " << v << "; must be a 16 bit value; range 0x0000 (0) to 0xFFFF (65535)" << std::endl;
            }
            return ok;
        }

        // setSlotVisibility() - sets our visibility boolean value
        bool IGraphic::setSlotVisibility(const base::Boolean* const x)
        {
            return setVisibility(x->asBool());
        }
        // setSlotMask - determines if we turn off our color guns or not
        bool IGraphic::setSlotMask(const base::Boolean* const x)
        {
            mask = x->asBool();
            return true;
        }


        //------------------------------------------------------------------------------
        // setVertices() -- sets the vertices of a graphic object
        //
        // example --
        //     vertices: { [ 1 2 3 ]  [ 4 5 6 ] [ 7 8 9 ] }
        // ---
        //------------------------------------------------------------------------------
        bool IGraphic::setSlotVertices(const base::PairStream* const x)
        {
            bool ok{ true };

            // Clear any old vertices
            setVertices(nullptr, 0);

            // allocate space for the vertices
            std::size_t n{ x->entries() };
            vertices = new base::Vec3d[n];

            // Get the vertices from the pair stream
            nv = 0;
            const base::IList::Item* item{ x->getFirstItem() };
            while (item != nullptr && nv < n) {
                const auto p{ dynamic_cast<const base::Pair*>(item->getValue()) };
                if (p != nullptr) {
                    const base::IObject* obj2{ p->object() };
                    const auto msg2{ dynamic_cast<const base::IList*>(obj2) };
                    if (msg2 != nullptr) {
                        float values[3];
                        auto n = msg2->getNumberList(values, 3);
                        if (n == 2) {
                            vertices[nv].set(values[0], values[1], 0.0f);
                            nv++;
                        }
                        else if (n == 3) {
                            vertices[nv].set(values[0], values[1], values[2]);
                            nv++;
                        }
                        else {
                            if (isMessageEnabled(MSG_WARNING)) {
                                std::cerr << "Graphic::setVertices: Coordinates not in [ x y ] or [ x y z ] form!" << std::endl;
                            }
                            ok = false;
                        }
                    }
                }
                item = item->getNext();
            }
            return ok;
        }

        //------------------------------------------------------------------------------
        // setSlotNormals() -- sets the normals of the vertices of the graphic object
        //
        // example --
        //     normals: { [ 1 2 3 ]  [ 4 5 6 ] [ 7 8 9 ] }
        //------------------------------------------------------------------------------
        bool IGraphic::setSlotNormals(const base::PairStream* const x)
        {
            bool ok{ true };

            // Clear any old normals
            setNormals(nullptr, 0);

            // allocate space for the vertices
            std::size_t n{ x->entries() };
            norms = new base::Vec3d[n];

            // Get the normals from the pair stream
            nn = 0;
            const base::IList::Item* item{ x->getFirstItem() };
            while (item != nullptr && nn < n) {
                const auto p{ dynamic_cast<const base::Pair*>(item->getValue()) };
                if (p != nullptr) {
                    const base::IObject* obj2{ p->object() };
                    const auto msg2{ dynamic_cast<const base::IList*>(obj2) };
                    if (msg2 != nullptr) {
                        float values[3]{};
                        std::size_t n{ msg2->getNumberList(values, 3) };
                        if (n == 2) {
                            norms[nn].set(values[0], values[1], 0.0f);
                            nn++;
                        }
                        else if (n == 3) {
                            norms[nn].set(values[0], values[1], values[2]);
                            nn++;
                        }
                        else {
                            if (isMessageEnabled(MSG_ERROR)) {
                                std::cerr << "IGraphic::setVertices: Coordinates not in [ x y ] or [ x y z ] form!" << std::endl;
                            }
                            ok = false;
                        }
                    }
                }
                item = item->getNext();
            }
            return ok;
        }

        //------------------------------------------------------------------------------
        // setTexCoord() -- sets the vertices of a graphic object
        //
        // example --
        //     texCoord: { [ 1 2 ]  [ 4 5 ] [ 7 8 ] }
        //
        //------------------------------------------------------------------------------
        bool IGraphic::setSlotTexCoord(const base::PairStream* const x)
        {
            bool ok{ true };

            // Clear any old texture coords
            setTextureCoord(nullptr, 0);

            // allocate space for the vertices
            std::size_t n{ x->entries() };
            texCoord = new base::Vec2d[n];

            // Get the vertices from the pair stream
            ntc = 0;
            const base::IList::Item* item{ x->getFirstItem() };
            while (item != nullptr && ntc < n) {
                const auto p{ dynamic_cast<const base::Pair*>(item->getValue()) };
                if (p != nullptr) {
                    const base::IObject* obj2{ p->object() };
                    const auto msg2{ dynamic_cast<const base::IList*>(obj2) };
                    if (msg2 != nullptr) {
                        float values[2];
                        std::size_t n{ msg2->getNumberList(values, 2) };
                        if (n == 2) {
                            texCoord[ntc].set(values[0], values[1]);
                            ntc++;
                        }
                        else {
                            if (isMessageEnabled(MSG_ERROR)) {
                                std::cerr << "IGraphic::setTexCoord: Coordinates not in [ s t ] form!" << std::endl;
                            }
                            ok = false;
                        }
                    }
                }
                item = item->getNext();
            }
            return ok;
        }

        //------------------------------------------------------------------------------
        // setSlotTextureName() -- sets the name of the texture
        //------------------------------------------------------------------------------
        bool IGraphic::setSlotTextureName(base::Identifier* x)
        {
            texName = x;
            return true;
        }

    }
}
