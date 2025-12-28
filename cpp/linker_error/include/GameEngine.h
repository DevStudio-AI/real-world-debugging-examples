#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

#include <string>
#include <vector>
#include <memory>

namespace GameEngine {

// Forward declarations
class Entity;
class Component;
class Renderer;

// =============================================================================
// BUG: Template class definition in header without inline/implementation
// =============================================================================

template<typename T>
class ResourceManager {
public:
    void load(const std::string& path);  // BUG: Definition needed in header
    T* get(const std::string& id);       // BUG: Definition needed in header
    void unload(const std::string& id);  // BUG: Definition needed in header
    
private:
    std::vector<T*> resources;
};

// =============================================================================
// BUG: Static member declaration without definition
// =============================================================================

class GameConfig {
public:
    static int screenWidth;       // BUG: Needs definition in .cpp
    static int screenHeight;      // BUG: Needs definition in .cpp
    static std::string gameName;  // BUG: Needs definition in .cpp
    static bool debugMode;        // BUG: Needs definition in .cpp
    
    static void loadConfig(const std::string& path);
    static void saveConfig(const std::string& path);
};

// =============================================================================
// BUG: Inline function with external linkage issues
// =============================================================================

// BUG: Non-inline function defined in header - multiple definition error
int calculateDamage(int baseDamage, int armor) {
    return baseDamage - (armor / 2);
}

// =============================================================================
// BUG: Virtual destructor not defined
// =============================================================================

class Component {
public:
    virtual ~Component();  // BUG: Declared but not defined anywhere
    virtual void update(float deltaTime) = 0;
    virtual void render() = 0;
    
    std::string getName() const { return name; }
    
protected:
    std::string name;
    Entity* owner;
};

// =============================================================================
// BUG: Pure virtual class with missing implementations
// =============================================================================

class Renderer {
public:
    virtual void initialize() = 0;
    virtual void shutdown() = 0;
    virtual void beginFrame() = 0;
    virtual void endFrame() = 0;
    virtual void drawSprite(int x, int y, int w, int h) = 0;
};

// =============================================================================
// BUG: Extern declaration without definition
// =============================================================================

extern Renderer* globalRenderer;     // BUG: Never defined
extern int maxEntities;              // BUG: Never defined
extern const char* engineVersion;    // BUG: Never defined

// =============================================================================
// Entity class with linker issues
// =============================================================================

class Entity {
public:
    Entity();
    Entity(const std::string& name);
    ~Entity();
    
    void addComponent(Component* component);
    void removeComponent(const std::string& name);
    Component* getComponent(const std::string& name);
    
    void update(float deltaTime);
    void render();
    
    // BUG: Static member declaration
    static int entityCount;  // BUG: Needs definition
    
    // BUG: Const static member - might need external definition
    static const int MAX_COMPONENTS = 32;
    
private:
    std::string entityName;
    std::vector<Component*> components;
    bool isActive;
    
    // BUG: Private static member
    static std::vector<Entity*> allEntities;  // BUG: Needs definition
};

// =============================================================================
// BUG: Class with missing method implementations
// =============================================================================

class AudioManager {
public:
    static AudioManager& getInstance();  // BUG: Singleton not implemented
    
    void playSound(const std::string& name);      // BUG: Not implemented
    void playMusic(const std::string& name);      // BUG: Not implemented
    void stopMusic();                              // BUG: Not implemented
    void setVolume(float volume);                  // BUG: Not implemented
    
private:
    AudioManager();  // BUG: Private constructor not implemented
    AudioManager(const AudioManager&) = delete;
    
    float masterVolume;
    bool isMuted;
};

// =============================================================================
// BUG: Namespace function declarations without definitions
// =============================================================================

namespace MathUtils {
    float lerp(float a, float b, float t);           // BUG: Not implemented
    float clamp(float value, float min, float max);  // BUG: Not implemented
    float randomRange(float min, float max);         // BUG: Not implemented
}

// =============================================================================
// BUG: Friend function declaration
// =============================================================================

class Vector2 {
public:
    float x, y;
    
    Vector2() : x(0), y(0) {}
    Vector2(float x, float y) : x(x), y(y) {}
    
    // BUG: Friend function declared but not defined
    friend Vector2 operator+(const Vector2& a, const Vector2& b);
    friend Vector2 operator-(const Vector2& a, const Vector2& b);
    friend Vector2 operator*(const Vector2& v, float scalar);
    friend float dot(const Vector2& a, const Vector2& b);
};

}  // namespace GameEngine

#endif // GAME_ENGINE_H
