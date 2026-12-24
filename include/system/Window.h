struct GLFWwindow;

struct Size {
    int width = 0;
    int height = 0;
};

class Window {
public:
    Window() = default;
    ~Window();

    // Disabilità copia
    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool open(int width, int height, const char* title);
    void close();
    bool shouldClose() const;

    // Inizio-Fine riempimento buffer
    void beginFrame() const;
    void endFrame() const;

    Size size() const;              // coordinate logiche (mouse, UI)
    Size framebufferSize() const;   // pixel reali (viewport)

    double getTime() const;
    GLFWwindow* handle() const { return handle_; }

private:
    GLFWwindow* handle_ = nullptr;
};
