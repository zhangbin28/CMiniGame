#ifdef __EMSCRIPTEN__
    #include <GLES3/gl3.h> 
#endif
#include <GLFW/glfw3.h>
#include <math.h>
#include <iostream>
#ifdef __EMSCRIPTEN__
    #include <emscripten.h>
#else
    #include <glad/glad.h>
#endif
#include <stdio.h>

// 顶点着色器源码
const char* vertexShaderSource = R"(
    attribute vec3 aPos;
    attribute vec3 aColor;
    uniform mat4 model;
    uniform mat4 view;
    uniform mat4 projection;
    varying vec3 vColor;
    void main() {
        gl_Position = projection * view * model * vec4(aPos, 1.0);
        vColor = aColor;
    }
)";
// 片元着色器源码
const char* fragmentShaderSource = R"(
    precision mediump float;
    varying vec3 vColor;
    void main() {
        gl_FragColor = vec4(vColor, 1.0);
    }
)";

float vertices[] = {
    // 位置           // 颜色
    -0.5f, -0.5f, -0.5f,  1, 0, 0,
     0.5f, -0.5f, -0.5f,  0, 1, 0,
     0.5f,  0.5f, -0.5f,  0, 0, 1,
    -0.5f,  0.5f, -0.5f,  1, 1, 0,
    -0.5f, -0.5f,  0.5f,  1, 0, 1,
     0.5f, -0.5f,  0.5f,  0, 1, 1,
     0.5f,  0.5f,  0.5f,  1, 1, 1,
    -0.5f,  0.5f,  0.5f,  0, 0, 0
};
unsigned int indices[] = {
    0,1,2, 2,3,0, // back
    4,5,6, 6,7,4, // front
    0,1,5, 5,4,0, // bottom
    2,3,7, 7,6,2, // top
    0,3,7, 7,4,0, // left
    1,2,6, 6,5,1  // right
};

GLFWwindow* window = nullptr;
unsigned int VAO, VBO, EBO, shaderProgram;
float lastTime = 0.0f;

// 简单4x4矩阵工具
void mat4_identity(float* m) {
    for(int i=0;i<16;++i) m[i]=0;
    m[0]=m[5]=m[10]=m[15]=1;
}
void mat4_perspective(float* m, float fovy, float aspect, float znear, float zfar) {
    float f = 1.0f / tanf(fovy/2);
    for(int i=0;i<16;++i) m[i]=0;
    m[0]=f/aspect; m[5]=f; m[10]=(zfar+znear)/(znear-zfar); m[11]=-1; m[14]=(2*zfar*znear)/(znear-zfar);
}
void mat4_translate(float* m, float x, float y, float z) {
    mat4_identity(m); m[12]=x; m[13]=y; m[14]=z;
}
void mat4_rotate_y(float* m, float angle) {
    mat4_identity(m);
    m[0]=cosf(angle); m[2]=sinf(angle);
    m[8]=-sinf(angle); m[10]=cosf(angle);
}
void mat4_mul(float* r, const float* a, const float* b) {
    float t[16];
    for(int i=0;i<4;++i) for(int j=0;j<4;++j) {
        t[i*4+j]=0; for(int k=0;k<4;++k) t[i*4+j]+=a[i*4+k]*b[k*4+j];
    }
    for(int i=0;i<16;++i) r[i]=t[i];
}

unsigned int compileShader(unsigned int type, const char* src) {
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    int success; glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success) {
        char info[512]; glGetShaderInfoLog(shader, 512, nullptr, info);
        std::cerr << "Shader compile error: " << info << std::endl;
    }
    return shader;
}

void draw_cube() {
    float time = (float)glfwGetTime();
    float model[16], rot[16], view[16], proj[16], mv[16];
    mat4_rotate_y(rot, time);
    mat4_translate(model, 0, 0, 0);
    mat4_mul(model, model, rot);
    mat4_translate(view, 0, 0, -3);
    mat4_perspective(proj, 3.14159f/4, 800.0f/600.0f, 0.1f, 100.0f);

    glUseProgram(shaderProgram);
    int loc;
    loc = glGetUniformLocation(shaderProgram, "model"); glUniformMatrix4fv(loc, 1, GL_FALSE, model);
    loc = glGetUniformLocation(shaderProgram, "view"); glUniformMatrix4fv(loc, 1, GL_FALSE, view);
    loc = glGetUniformLocation(shaderProgram, "projection"); glUniformMatrix4fv(loc, 1, GL_FALSE, proj);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
}

void render_loop() {
    glClearColor(0.1f, 0.1f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    draw_cube();
    glfwSwapBuffers(window);
    glfwPollEvents();
}

void setup() {
    // 着色器
    unsigned int vs = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    unsigned int fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vs);
    glAttachShader(shaderProgram, fs);
    glBindAttribLocation(shaderProgram, 0, "aPos");
    glBindAttribLocation(shaderProgram, 1, "aColor");
    glLinkProgram(shaderProgram);
    glDeleteShader(vs); glDeleteShader(fs);

    // VAO/VBO/EBO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6*sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);
    glEnable(GL_DEPTH_TEST);
}

void error_callback(int error, const char* description)
{
    std::cerr << "GLFW Error" << error << ": " << description << std::endl;
}

int main() {
    glfwSetErrorCallback(error_callback);

    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW" << std::endl;
        return -1;
    }

    window = glfwCreateWindow(800, 600, "Rotating Cube", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
#ifndef __EMSCRIPTEN__
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD" << std::endl;
        return -1;
    }
#endif
    setup();

#ifdef __EMSCRIPTEN__
    emscripten_set_main_loop(render_loop, 0, 1);
#else
    while (!glfwWindowShouldClose(window)) {
        render_loop();
    }
#endif
    glfwTerminate();
    return 0;
}