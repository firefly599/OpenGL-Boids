#include "config.h"

#include "triangle_mesh.h"

using namespace std;

// Loads in a specified shader source file
unsigned int make_module(const string& filepath, unsigned int module_type){
    ifstream file; 
    stringstream bufferedLines;
    string line; 

    file.open(filepath);
    while(getline(file, line)){
        bufferedLines << line << "\n"; 
    }

    string shaderSource = bufferedLines.str();
    const char* shaderSrc = shaderSource.c_str();
    bufferedLines.str("");
    file.close();

    unsigned int shaderModule = glCreateShader(module_type);
    glShaderSource(shaderModule, 1, &shaderSrc, NULL);
    glCompileShader(shaderModule);

    int success;
    glGetShaderiv(shaderModule, GL_COMPILE_STATUS, &success);
    if (!success){
        char errorLog[1024];

        glGetShaderInfoLog(shaderModule, 1024, NULL, errorLog);
        cout << "Shader Module compilation error:\n" << errorLog << endl;
    }

    return shaderModule;
}

unsigned int make_shader(const string& vertex_filepath, const string fragment_filepath){
    vector<unsigned int> modules;
    modules.push_back(make_module(vertex_filepath, GL_VERTEX_SHADER));
    modules.push_back(make_module(fragment_filepath, GL_FRAGMENT_SHADER));

    unsigned int shader = glCreateProgram();
    for (unsigned int shaderModule:  modules){
        glAttachShader(shader, shaderModule);
    }

    glLinkProgram(shader);

    int success;
    glGetProgramiv(shader, GL_LINK_STATUS, &success);
    if (!success){
        char errorLog[1024];
        glGetProgramInfoLog(shader, 1024, NULL, errorLog);
        cout << "Shader Linking error:\n" << errorLog << endl; 
    }

    for (unsigned int shaderModule : modules){
        glDeleteShader(shaderModule);
    }

    return shader;
}

int main(){
    
    ifstream file;
    string line;

    string vertexFile = "C:/Users/Nikolai/Documents/VSCode/Boids/src/shader/vertex.txt";
    string fragmentFile = "C:/Users/Nikolai/Documents/VSCode/Boids/src/shader/fragment.txt";

    file.open(fragmentFile);
    while (getline(file, line)){
        cout<< line << endl;
    }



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

    TriangleMesh* triangle = new TriangleMesh();

    unsigned int shader = make_shader(vertexFile, fragmentFile);


    while (!glfwWindowShouldClose(window)){

        glfwPollEvents();
        glClear(GL_COLOR_BUFFER_BIT);

        

        glUseProgram(shader);
        triangle->draw();
        

        glfwSwapBuffers(window);
    }

    glDeleteProgram(shader);

    delete triangle;
    glfwTerminate();

    return 0;
}



