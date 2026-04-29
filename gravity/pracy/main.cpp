#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>

// --- ANN Data ---
float weights_input_hidden[3][2] = { {0.5, -0.3}, {0.8, 0.2}, {-0.6, 0.7} };
float weights_hidden_output[2] = { 0.4, -0.7 };
float hidden_activations[2] = {0};
float output_activation = 0;

// Sigmoid activation
float sigmoid(float x) {
    return 1.0f / (1.0f + exp(-x));
}

// Forward pass
void forward_pass(float input[3]) {
    for (int j = 0; j < 2; j++) {
        hidden_activations[j] = 0;
        for (int i = 0; i < 3; i++) hidden_activations[j] += input[i] * weights_input_hidden[i][j];
        hidden_activations[j] = sigmoid(hidden_activations[j]);
    }
    output_activation = 0;
    for (int j = 0; j < 2; j++) output_activation += hidden_activations[j] * weights_hidden_output[j];
    output_activation = sigmoid(output_activation);
}

// Draw a filled circle at (x, y) with radius r and color
void drawNeuron(float x, float y, float r, float value) {
    glColor3f(value, 0.0f, 1.0f - value);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 100; i++) {
        float angle = 2.0f * 3.14159f * i / 100;
        glVertex2f(x + cos(angle) * r, y + sin(angle) * r);
    }
    glEnd();
}

// Draw a line for weight with thickness and color
void drawWeight(float x1, float y1, float x2, float y2, float weight) {
    glLineWidth(fabs(weight) * 5.0f);
    glColor3f(weight > 0 ? 0 : 1, 0, weight < 0 ? 0 : 1);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

// --- Render ANN ---
void render() {
    glClear(GL_COLOR_BUFFER_BIT);

    float input_positions[3][2] = { {-0.8f, -0.5f}, {0.0f, -0.5f}, {0.8f, -0.5f} };
    float hidden_positions[2][2] = { {-0.4f, 0.0f}, {0.4f, 0.0f} };
    float output_position[2] = { 0.0f, 0.5f };

    float inputs[3] = { 1.0f, 0.5f, -0.5f };
    forward_pass(inputs);

    // Draw weights (input → hidden)
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 2; j++)
            drawWeight(input_positions[i][0], input_positions[i][1],
                       hidden_positions[j][0], hidden_positions[j][1],
                       weights_input_hidden[i][j]);

    // Draw weights (hidden → output)
    for (int j = 0; j < 2; j++)
        drawWeight(hidden_positions[j][0], hidden_positions[j][1],
                   output_position[0], output_position[1],
                   weights_hidden_output[j]);

    // Draw neurons
    for (int i = 0; i < 3; i++)
        drawNeuron(input_positions[i][0], input_positions[i][1], 0.05f, inputs[i]);
    for (int j = 0; j < 2; j++)
        drawNeuron(hidden_positions[j][0], hidden_positions[j][1], 0.05f, hidden_activations[j]);
    drawNeuron(output_position[0], output_position[1], 0.08f, output_activation);
}

int main() {
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(600, 600, "ANN Visualization", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK) {
        std::cout << "Failed to initialize GLEW\n";
        return -1;
    }

    glClearColor(1,1,1,1); // White background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1, 1, -1, 1, -1, 1);

    while (!glfwWindowShouldClose(window)) {
        render();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
/*#include<gl/glew.h>
#include<iostream>
#include<GLFW/glfw3.h>
main()
if(!glewInit()){
    cout<<"failed to initilize glew
returnn;
}
glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3 );
glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
glfwWindow*window=glfwCreateWindow(80,600,"open gl",NULL,NULL);
if(!window){
  cout<<"failed to create window"<<endl;
  glfwTerminate();
  return;
}
glfwMakeContextCurrent(window);
glEnable(GL_DEPTH_TEST);
glfwSwapInterval(1);
glewExperimental=GL_TRUE;
GLenum glewstatus=glewInit()*/
