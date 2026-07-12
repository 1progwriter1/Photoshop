#include <api_impl/sfm.hpp>
#include <assert.h>
#include <api_impl/canvas.hpp>
#include <cstdint>
#include <memory>
#include <api_impl/windows.hpp>
#include <sys/my_exceptions.hpp>


namespace psapi
{


namespace sfm
{


std::unique_ptr<ITexture> ITexture::create()
{
    return std::make_unique<Texture>();
}


std::unique_ptr<ISprite> ISprite::create()
{
    return std::make_unique<Sprite>();
}


RenderWindow::RenderWindow( unsigned int width, unsigned int height, const std::string& title)
    : window_( sf::VideoMode({width, height}), title)
{
    setFps( 60);
}


void RenderWindow::setFps( float fps)
{
    fps_ = fps;
    window_.setFramerateLimit( fps);
}


float RenderWindow::getFps() const
{
    return fps_;
}


bool RenderWindow::isOpen() const
{
    return window_.isOpen();
}


void RenderWindow::clear()
{
    window_.clear();
}


void RenderWindow::display()
{
    window_.display();
}


void RenderWindow::close()
{
    window_.close();
}


sf::RenderWindow &RenderWindow::getWindow()
{
    return window_;
}


const sf::RenderWindow &RenderWindow::getWindow() const
{
    return window_;
}


vec2u RenderWindow::getSize() const
{
    return vec2u( window_.getSize().x, window_.getSize().y);
}


bool RenderWindow::pollEvent( Event& event)
{
    auto sfEvent = window_.pollEvent();

    if ( !sfEvent )
    {
        return false;
    }

    if ( sfEvent->getIf<sf::Event::Closed>() )
    {
        event.type = Event::Closed;
    }
    else if ( const auto *resized = sfEvent->getIf<sf::Event::Resized>() )
    {
        event.type = Event::Resized;
        event.size.width  = resized->size.x;
        event.size.height = resized->size.y;
    }
    else if ( sfEvent->getIf<sf::Event::FocusLost>() )
    {
        event.type = Event::LostFocus;
    }
    else if ( sfEvent->getIf<sf::Event::FocusGained>() )
    {
        event.type = Event::GainedFocus;
    }
    else if ( const auto *text_entered = sfEvent->getIf<sf::Event::TextEntered>() )
    {
        event.type = Event::TextEntered;
        event.text.unicode = text_entered->unicode;
    }
    else if ( const auto *key_pressed = sfEvent->getIf<sf::Event::KeyPressed>() )
    {
        event.type = Event::KeyPressed;
        event.key.code = static_cast<Keyboard::Key>(key_pressed->code);
        event.key.alt     = key_pressed->alt;
        event.key.control = key_pressed->control;
        event.key.shift   = key_pressed->shift;
        event.key.system  = key_pressed->system;
    }
    else if ( const auto *key_released = sfEvent->getIf<sf::Event::KeyReleased>() )
    {
        event.type = Event::KeyReleased;
        event.key.code = static_cast<Keyboard::Key>(key_released->code);
        event.key.alt     = key_released->alt;
        event.key.control = key_released->control;
        event.key.shift   = key_released->shift;
        event.key.system  = key_released->system;
    }
    else if ( const auto *mouse_wheel = sfEvent->getIf<sf::Event::MouseWheelScrolled>() )
    {
        event.type = Event::MouseWheelScrolled;
        event.mouseWheel.delta = mouse_wheel->delta;
        event.mouseWheel.x     = mouse_wheel->position.x;
        event.mouseWheel.y     = mouse_wheel->position.y;
        event.mouseWheel.wheel = mouse_wheel->wheel == sf::Mouse::Wheel::Horizontal ?
                                                        sfm::Mouse::Wheel::Horizontal :
                                                        sfm::Mouse::Wheel::Vertical;
    }
    else if ( const auto *mouse_button = sfEvent->getIf<sf::Event::MouseButtonPressed>() )
    {
        event.type = Event::MouseButtonPressed;
        event.mouseButton.button = static_cast<Mouse::Button>(mouse_button->button);
        event.mouseButton.x = mouse_button->position.x;
        event.mouseButton.y = mouse_button->position.y;
    }
    else if ( const auto *mouse_button = sfEvent->getIf<sf::Event::MouseButtonReleased>() )
    {
        event.type = Event::MouseButtonReleased;
        event.mouseButton.button = static_cast<Mouse::Button>(mouse_button->button);
        event.mouseButton.x = mouse_button->position.x;
        event.mouseButton.y = mouse_button->position.y;
    }
    else if ( const auto *mouse_move = sfEvent->getIf<sf::Event::MouseMoved>() )
    {
        event.type = Event::MouseMoved;
        event.mouseMove.x = mouse_move->position.x;
        event.mouseMove.y = mouse_move->position.y;
    }
    else if ( sfEvent->getIf<sf::Event::MouseEntered>() )
    {
        event.type = Event::MouseEntered;
    }
    else if ( sfEvent->getIf<sf::Event::MouseLeft>() )
    {
        event.type = Event::MouseLeft;
    }
    else
    {
        event.type = Event::Unknown;
    }

    return true;
}

void RenderWindow::draw( Drawable *target)
{
    if (target)
    {
        target->draw( this);
    }
}


PixelsArray::PixelsArray( size_t init_size)
    :   pixels_( sf::PrimitiveType::Points, init_size), size_( init_size) {}


void PixelsArray::setColor( const Color &color, size_t ind)
{
    pixels_[ind].color = sf::Color( color.r, color.g, color.b, color.a);
}


Color PixelsArray::getColor( size_t ind) const
{
    sf::Color color = pixels_[ind].color;

    return Color( color.r, color.g, color.b, color.a);
}


void PixelsArray::setPosition(const vec2i &coord, size_t ind)
{
    pixels_[ind].position = sf::Vector2f( static_cast<float>( coord.x), static_cast<float>( coord.y));
}


void PixelsArray::setPosition(const vec2f &coord, size_t ind)
{
    pixels_[ind].position = sf::Vector2f( coord.x, coord.y);
}


void PixelsArray::setPosition(const vec2d &coord, size_t ind)
{
    pixels_[ind].position = sf::Vector2f( static_cast<float>( coord.x), static_cast<float>( coord.y));
}


void PixelsArray::setPosition(int x, int y, size_t ind)
{
    pixels_[ind].position = sf::Vector2f( static_cast<float>( x), static_cast<float>( y));
}


void PixelsArray::setPosition(float x, float y, size_t ind)
{
    pixels_[ind].position = sf::Vector2f( x, y);
}


void PixelsArray::setPosition(double x, double y, size_t ind)
{
    pixels_[ind].position = sf::Vector2f( static_cast<float>( x), static_cast<float>( y));
}


void PixelsArray::draw( IRenderWindow *renderWindow) const
{
    assert( renderWindow );

    RenderWindow *w_ptr = dynamic_cast<RenderWindow *>( renderWindow);
    assert( w_ptr && "Failed to cast IRenderWindow to RenderWindow" );

    w_ptr->getWindow().draw( pixels_);
}


void Image::create(unsigned int width, unsigned int height, const Color &color /*= Color(0, 0, 0)*/)
{
    image_.resize( {width, height}, sf::Color( color.r, color.g, color.b, color.a));
}


void Image::create(vec2u size, const Color &color /*= Color(0, 0, 0)*/)
{
    create( size.x, size.y, color);
}


void Image::create(unsigned int width, unsigned int height, const Color *pixels)
{
    image_.resize( {width, height}, reinterpret_cast<const std::uint8_t *>( pixels));
}


void Image::create(vec2u size, const Color *pixels)
{
    create( size.x, size.y, pixels);
}


bool Image::loadFromFile(const std::string &filename)
{
    return image_.loadFromFile( filename);
}


bool Image::saveToFile(const std::string &filename)
{
    return image_.saveToFile( filename);
}


vec2u Image::getSize() const
{
    return vec2u( image_.getSize().x, image_.getSize().y);
}


void Image::setPixel(unsigned int x, unsigned int y, const Color &color)
{
    image_.setPixel( {x, y}, sf::Color( color.r, color.g, color.b, color.a));
}


void Image::setPixel(vec2u pos, const Color &color)
{
    setPixel( pos.x, pos.y, color);
}


Color Image::getPixel(unsigned int x, unsigned int y) const
{
    sf::Color color = image_.getPixel( {x, y});

    return Color( color.r, color.g, color.b, color.a);
}


Color Image::getPixel(vec2u pos) const
{
    return getPixel( pos.x, pos.y);
}


vec2i Image::getPos() const
{
    return pos_;
}


void Image::setPos(const vec2i &pos)
{
    pos_ = pos;
}


std::unique_ptr<IImage> IImage::create()
{
    return std::make_unique<Image>();
}


bool Texture::create(unsigned int width, unsigned int height)
{
    return texture_.resize( {width, height});
}


bool Texture::loadFromFile(const std::string& filename, const IntRect& area /*= IntRect()*/)
{
    sf::IntRect sf_area({area.pos.x, area.pos.y},
                        {static_cast<int>(area.size.x), static_cast<int>(area.size.y)});
    return texture_.loadFromFile( filename, false, sf_area);
}


bool Texture::loadFromMemory(const void* data, std::size_t size, const IntRect& area /*= IntRect()*/)
{
    sf::IntRect sf_area( {area.pos.x, area.pos.y},
                         {static_cast<int>(area.size.x), static_cast<int>(area.size.y)});
    return texture_.loadFromMemory( data, size, false, sf_area);
}


vec2u Texture::getSize() const
{
    return vec2u( texture_.getSize().x, texture_.getSize().y);
}


std::unique_ptr<IImage> Texture::copyToImage() const
{
    assert( 0 && "Not implemented" );

    return nullptr;
}


void Texture::update(const IImage *image)
{
    texture_.update(dynamic_cast<const Image *>( image)->image_);
}


void Texture::update(const Color *pixels)
{
    assert( pixels );

    vec2u size = getSize();
    texture_.update( reinterpret_cast<const std::uint8_t *>( pixels), {size.x, size.y}, {0, 0});
}


const sf::Texture *Texture::get() const
{
    return &texture_;
}


void Texture::update(const Color *pixels, unsigned int width, unsigned int height, unsigned int x, unsigned int y)
{
    assert( pixels );

    texture_.update( reinterpret_cast<const std::uint8_t *>( pixels), {width, height}, {x, y});
}


Sprite::Sprite()
    : sprite_( empty_texture_) {}


void Sprite::setTexture(const ITexture *texture, bool reset_rect /*= false*/)
{
    sprite_.setTexture( static_cast<const Texture *>( texture)->texture_, reset_rect);
}


void Sprite::setTextureRect(const IntRect &rectangle)
{
    sf::IntRect sf_area({rectangle.pos.x, rectangle.pos.y},
                        {static_cast<int>(rectangle.size.x), static_cast<int>(rectangle.size.y)});
    sprite_.setTextureRect( sf_area);
}


void Sprite::setPosition(float x, float y)
{
    sprite_.setPosition( {x, y});
}


void Sprite::setPosition(const vec2f &pos)
{
    sprite_.setPosition( {pos.x, pos.y});
}


void Sprite::setScale(float factorX, float factorY)
{
    sprite_.setScale( {factorX, factorY});
}

Color Sprite::getColor() const
{
    assert( 0 && "Not implemented" );

    return Color(0, 0, 0, 0);
}


vec2u Sprite::getSize() const
{
    return vec2u( sprite_.getTextureRect().size.x, sprite_.getTextureRect().size.y);
}


void Sprite::setColor(const Color &color)
{
    sprite_.setColor( sf::Color( color.r, color.g, color.b, color.a));
}


void Sprite::setRotation(float angle)
{
    sprite_.setRotation( sf::degrees( angle));
}


const vec2f Sprite::getPosition() const
{
    return vec2f( sprite_.getPosition().x, sprite_.getPosition().y);
}


IntRect Sprite::getGlobalBounds() const
{
    sf::IntRect sf_rect = sprite_.getTextureRect();
    IntRect rect = {};
    rect.pos.x = sf_rect.position.x;
    rect.pos.y = sf_rect.position.y;
    rect.size.x = sf_rect.size.y;
    rect.size.y= sf_rect.size.x;

    return rect;
}


void Sprite::draw( IRenderWindow *renderWindow) const
{
    assert( renderWindow );

    static_cast<RenderWindow *>( renderWindow)->getWindow().draw( sprite_);
}


bool Font::loadFromFile( const std::string &filename)
{
    return font_.openFromFile( filename);
}


std::unique_ptr<IFont> IFont::create()
{
    return std::make_unique<Font>();
}


const sf::Font &Font::getFont() const
{
    return font_;
}


std::unique_ptr<IText> IText::create()
{
    return std::make_unique<Text>();
}


Text::Text()
    : text_( fallback_font_) {}


void Text::setString(const std::string& string)
{
    text_.setString( string);
}


void Text::setFont(const IFont* font)
{
    const Font *my_font = static_cast<const Font *>(font);
    text_.setFont(my_font->getFont());
}


void Text::setCharacterSize(unsigned int size)
{
    text_.setCharacterSize( size);
}


void Text::setStyle(uint32_t style)
{
    text_.setStyle( style);
}


void Text::setFillColor(const Color* color)
{
    assert( color );

    text_.setFillColor( sf::Color( color->r, color->g, color->b, color->a));
}


void Text::setOutlineColor(const Color* color)
{
    assert( color );

    text_.setOutlineColor( sf::Color( color->r, color->g, color->b, color->a));
}


void Text::setOutlineThickness(float thickness)
{
    text_.setOutlineThickness( thickness);
}


void Text::setPos(const vec2f &pos)
{
    text_.setPosition({pos.x, pos.y});
}


void Text::setSize(const vec2f &size)
{
    text_.setCharacterSize(static_cast<unsigned int>(size.x));
}

sf::Text &Text::getText()
{
    return text_;
}


void Text::draw(IRenderWindow *renderWindow) const
{
    assert( renderWindow );

    static_cast<RenderWindow *>( renderWindow)->getWindow().draw( text_);
}


IntRect Text::getGlobalBounds() const
{
    sf::FloatRect rect = text_.getGlobalBounds();
    return IntRect(vec2i(rect.position.x, rect.position.y), vec2u(rect.size.x, rect.size.y));
}


RectangleShape::RectangleShape()
    :   color_( Color()), outline_color_( Color()), size_( vec2u()), pos_( vec2f()), scale_( vec2f()) {}


RectangleShape::~RectangleShape() {}


std::unique_ptr<IRectangleShape> IRectangleShape::create(unsigned int width, unsigned int height)
{
    std::unique_ptr<RectangleShape> shape = std::make_unique<RectangleShape>();
    shape->setSize(vec2u(width, height));
    return shape;
}


void RectangleShape::setTexture(const ITexture *texture)
{
    assert( texture );

    shape_.setTexture( static_cast<const Texture *>( texture)->get());
}


void RectangleShape::setFillColor(const Color &color)
{
    color_ = color;

    shape_.setFillColor( sf::Color( color.r, color.g, color.b, color.a));
}


void RectangleShape::setPosition(const vec2i &pos)
{
    setPosition( vec2f( pos.x, pos.y));
}


void RectangleShape::setPosition(const vec2f &pos)
{
    pos_ = pos;

    shape_.setPosition( {pos.x, pos.y});
}


void RectangleShape::setPosition(const vec2d &pos)
{
    setPosition( vec2f( pos.x, pos.y));
}


void RectangleShape::setScale(const vec2f &scale)
{
    scale_ = scale;
    shape_.setScale( {scale.x, scale.y});
}


void RectangleShape::setSize(const vec2u &size)
{
    size_ = size;

    shape_.setSize( sf::Vector2f( size.x, size.y));
}


void RectangleShape::setRotation(float angle)
{
    shape_.setRotation( sf::degrees( angle));
}


void RectangleShape::setOutlineColor(const Color &color)
{
    outline_color_ = color;

    shape_.setOutlineColor( sf::Color( color.r, color.g, color.b, color.a));
}


void RectangleShape::setOutlineThickness(float thickness)
{
    shape_.setOutlineThickness( thickness);
}


float RectangleShape::getRotation() const
{
    return shape_.getRotation().asDegrees();
}


vec2f RectangleShape::getScale() const
{
    return scale_;
}


vec2f RectangleShape::getPosition() const
{
    return pos_;
}


const Color &RectangleShape::getFillColor() const
{
    return color_;
}


vec2u RectangleShape::getSize() const
{
    return size_;
}


float RectangleShape::getOutlineThickness() const
{
    return shape_.getOutlineThickness();
}


void RectangleShape::draw( IRenderWindow *renderWindow) const
{
    assert( renderWindow );
    static_cast<RenderWindow *>( renderWindow)->getWindow().draw( shape_);
}


const Color &RectangleShape::getOutlineColor() const
{
    return outline_color_;
}


const IImage *RectangleShape::getImage() const
{
    sf::RenderTexture texture;
    if ( !texture.resize( {CANVAS_SECTOR_SIZE.x, CANVAS_SECTOR_SIZE.y}) )
        throw MY_EXCEPTION( "Failed to create render texture", nullptr);

    texture.draw( shape_);
    texture.display();

    sf::Image image = texture.getTexture().copyToImage();

    image_ = std::make_unique<Image>();
    image_->create( CANVAS_SECTOR_SIZE, reinterpret_cast<const Color *>( image.getPixelsPtr()));

    return image_.get();
}


void RectangleShape::move(const vec2f &offset)
{
    assert( 0 && "Not implemented");
}


static std::unique_ptr<IRectangleShape> create(unsigned int width = 0, unsigned int height = 0);
static std::unique_ptr<IRectangleShape> create(const vec2u &size = vec2u(0, 0));


void EllipseShape::setTexture(const ITexture *texture)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setFillColor(const Color &color)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setPosition(const vec2i &pos)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setPosition(const vec2f &pos)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setPosition(const vec2d &pos)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setScale(const vec2f &scale)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setSize(const vec2u &size)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setRotation(float angle)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setOutlineColor(const Color &color)
{
    assert( 0 && "Not implemented");
}


void EllipseShape::setOutlineThickness(float thickness)
{
    assert( 0 && "Not implemented");
}


float EllipseShape::getRotation() const
{
    assert( 0 && "Not implemented");

    return 0;
}


vec2f EllipseShape::getScale() const
{
    assert( 0 && "Not implemented");

    return vec2f();
}


vec2f EllipseShape::getPosition() const
{
    assert( 0 && "Not implemented");

    return vec2f();
}


const Color &EllipseShape::getFillColor() const
{
    assert( 0 && "Not implemented" );

    return *new Color();
}


vec2u EllipseShape::getSize() const
{
    assert( 0 && "Not implemented");

    return vec2u();
}


float EllipseShape::getOutlineThickness() const
{
    assert( 0 && "Not implemented");

    return 0;
}


const Color &EllipseShape::getOutlineColor() const
{
    assert( 0 && "Not implemented");

    return *new Color();
}


const IImage *EllipseShape::getImage() const
{
    assert( 0 && "Not implemented");

    return nullptr;
}


void EllipseShape::move(const vec2f &offset)
{
    assert( 0 && "Not implemented");
}

// * Mouse implementation


bool Mouse::isButtonPressed( Button button)
{
    return sf::Mouse::isButtonPressed( sf::Mouse::Button( button));
}


vec2i Mouse::getPosition()
{
    sf::Vector2i pos = sf::Mouse::getPosition();
    return vec2i( pos.x, pos.y);
}


vec2i Mouse::getPosition(const IRenderWindow *relative_to)
{
    const RenderWindow *window = dynamic_cast<const RenderWindow *>( relative_to);
    assert( window && "Failed to cast to RenderWindow" );

    sf::Vector2i pos = sf::Mouse::getPosition( window->getWindow());

    return vec2i( pos.x, pos.y);
}


void Mouse::setPosition(const vec2i &position)
{
    sf::Mouse::setPosition( sf::Vector2i( position.x, position.y));
}

void Mouse::setPosition(const vec2i &position, const IRenderWindow *relative_to)
{
    const RenderWindow *window = dynamic_cast<const RenderWindow *>( relative_to);
    assert( window && "Failed to cast to RenderWindow" );

    sf::Mouse::setPosition( sf::Vector2i( position.x, position.y), window->getWindow());
}


// * end of mouse implementation

} // namespace sfm


} // namespace psapi
