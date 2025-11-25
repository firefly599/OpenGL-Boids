#include "config.h"

using namespace std;
int main(){
    cout << "Hello world" << endl;

    if (!glfwInit()){
        cout << "GLFW couldnt start" << endl;
        return -1; 
    }

    GLFWwindow* window = glfwCreateWindow(640, 480, "My Window", NULL, NULL);

    if (!window){
        cout << "Failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }
    

    // Context we are drawing to
    glfwMakeContextCurrent(window);

    // Tells glad to find all functionality
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        cout << "Failed to initialize GLAD" << endl;
        glfwTerminate();
        return -1; 
    }

    glClearColor(0.25f, 0.5f, 0.75f, 1.0f);

    while (!glfwWindowShouldClose(window)){
        glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);

        glfwPollEvents();
    }
    glfwTerminate();

    return 0;
}