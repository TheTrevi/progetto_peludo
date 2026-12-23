#include <GLFW/glfw3.h>
#include <functional>
#include <unordered_map>
#include <vector>

enum class EventType {
    WindowClose,
    WindowResize,
    FramebufferResize,
    ContentScale,
    KeyPressed,
    KeyReleased,
    KeyRepeated,
    CharInput,
    MouseScroll,
    MouseMove,
    MousePressed,
    MouseReleased
};

struct Event {
    EventType type;

    union {
        struct { unsigned int width, height; }  resize;
        struct { double x, y; }                  vec2;
        struct { int key; }                     key;
        struct { unsigned int codepoint; }      charInput;
        struct { int button; double x,y;}                  mouseButton;
    };
};


// L'idea è quella di catturrare tutte gli eventi che ci interessano di openGL,
// per ognuno creiamo uno Struct Event con i propri dati utili, e poi chiamare
// una funzione unica penso "dispatch" che in base al EventType dentro Event
// andrà a chiamare tutte le callbacks salvate di quel tipo in ordine di registrazione.
// Gli eventi vengono consumati se la funzione chiamata ritorna true.
class EventManager {
    public:
        static void attach(GLFWwindow* window) {
            glfwSetMouseButtonCallback(window, mouseButtonCallback);
            glfwSetKeyCallback(window, keyCallback);
            glfwSetCharCallback(window, charCallback);
            glfwSetWindowSizeCallback(window, windowResizeCallback);
            glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
            glfwSetWindowContentScaleCallback(window, contentScaleCallback);
            glfwSetWindowCloseCallback(window, windowCloseCallback);
            glfwSetCursorPosCallback(window, cursorPosCallback);
            glfwSetScrollCallback(window, cursorScrollCallback);
        }


        static void subscribe(EventType, std::function<bool(const Event&)>);
        // static void unsubscribe(EventType, unsigned int);
        static void clearAllListeners();


    private:
        // Ritorna una reference, perché il puntatore bisogna deferenziarlo ogni volta
        // e così non è mai nullptr.
        static std::unordered_map<EventType, std::vector<std::function<bool(const Event&)>>>& getEventListeners() {
            static std::unordered_map<EventType, std::vector<std::function<bool(const Event&)>>> mappa;
            return mappa;
        };

        void static dispatch(Event&);

        // Capture Functions
        void static mouseButtonCallback(GLFWwindow*, int, int, int);
        void static keyCallback(GLFWwindow*, int, int, int, int);
        void static charCallback(GLFWwindow*, unsigned int);
        void static windowResizeCallback(GLFWwindow*, int, int);
        void static framebufferSizeCallback(GLFWwindow*, int, int);
        void static contentScaleCallback(GLFWwindow*, float, float);
        void static windowCloseCallback(GLFWwindow*);
        void static cursorPosCallback(GLFWwindow*, double, double);
        void static cursorScrollCallback(GLFWwindow*, double, double);
};
