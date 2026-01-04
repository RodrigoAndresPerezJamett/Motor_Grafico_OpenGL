#include "hdr/Camera.h"

bool   Camera::firstMouse = true;
double Camera::lastX = WIDTH;  //TODO: Manejar width y height al agrandar o achicar ventana
double Camera::lastY = HEIGHT; //TODO: Manejar width y height al agrandar o achicar ventana
float  Camera::sensitivity = 0.1f;

glm::vec3 Camera::position = glm::vec3(0.0f, 0.0f, 3.0f);
glm::vec3 Camera::front    = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 Camera::up       = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 Camera::right    = glm::vec3(1.0f, 0.0f, 0.0f);

float  Camera::fov = 45.0f;

glm::vec4 QuatRotate(glm::vec3 pointToRotate, glm::vec3 rotationAxis, double angle);
glm::vec4 QuatMult(glm::vec4 q1, glm::vec4 q2);


Camera::Camera(GLFWwindow * window)
{
	this->window = window;

	this->speed = 6.0f;

	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetScrollCallback(window, scroll_callback);
}

Camera::~Camera()
{
}

void Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime)
{
	float speed = this->speed * deltaTime;

	if (direction == FORWARD)
		position += front * speed;
	else if (direction == BACKWARD)
		position -= front * speed;
	else if (direction == LEFT)
		position -= glm::vec3(right.x, right.y, right.z) * speed;
	else if (direction == RIGHT)
		position += glm::vec3(right.x, right.y, right.z) * speed;
	else if (direction == UP)
		position += glm::vec3(up.x, up.y, up.z) * speed;
	else if (direction == DOWN)
		position -= glm::vec3(up.x, up.y, up.z) * speed;
	else if (direction == ROLL_LEFT)
		Roll(-rollDegreeAngle);
	else if (direction == ROLL_RIGHT)
		Roll(rollDegreeAngle);
}

glm::mat4 Camera::GetViewMatrix()
{
	return glm::lookAt(glm::vec3(position), glm::vec3(position) + glm::vec3(front), glm::vec3(up));
}

glm::mat4 Camera::GetProjectionMatrix()
{
	return glm::perspective(glm::radians(fov), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);
}

void Camera::mouse_callback(GLFWwindow * window, double xpos, double ypos)
{
	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	double xoffset = lastX - xpos;
	double yoffset = lastY - ypos;
	lastX = xpos;
	lastY = ypos;

	xoffset *= sensitivity;
	yoffset *= sensitivity;

	front = glm::normalize(QuatRotate(front, up, glm::radians(xoffset)));
	right = glm::normalize(QuatRotate(right, up, glm::radians(xoffset)));

	front = glm::normalize(QuatRotate(front, right, glm::radians(yoffset)));
	up = glm::normalize(QuatRotate(up, right, glm::radians(yoffset)));

}

void Camera::scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	fov -= (float)yoffset;
	if (fov < 1.0f)
		fov = 1.0f;
	if (fov > 45.0f)
		fov = 45.0f;
}

void Camera::Roll(float angle)
{
	right = glm::normalize(QuatRotate(right, front, glm::radians(angle)));
	up = glm::normalize(QuatRotate(up, front, glm::radians(angle)));

}


glm::vec4 QuatRotate(glm::vec3 pointToRotate, glm::vec3 rotationAxis, double angle)
{

	float a = cos(angle / 2);
	float b = rotationAxis.x * sin(angle / 2);
	float c = rotationAxis.y * sin(angle / 2);
	float d = rotationAxis.z * sin(angle / 2);

	//h  = a + bi + cj + dk
	//h_ = a - bi - cj - dk

	glm::vec4 h  = glm::vec4(b, c, d, a);
	glm::vec4 h_ = glm::vec4(-b, -c, -d, a);
	
	//h*p*h_
	glm::vec4 result = QuatMult(h, glm::vec4(pointToRotate, 0.0f));
	result = QuatMult(result, h_);
	
	return result;
}

glm::vec4 QuatMult(glm::vec4 q1, glm::vec4 q2)
{	
	// q1 = a + bi + cj + dk
	// q2 = e + fi + gj + hk

	/*
	   q1 * q2 =  (b*e + a * f + c * h - d * g) i +
				  (a*g - b * h + c * e + d * f) j +
				  (a*h + b * g - c * f + d * e) k +
				  a*e - b * f - c * g - d * h
	*/

	glm::vec4 result = glm::vec4(
		q1.w * q2.x + q1.x * q2.w + q1.y * q2.z - q1.z * q2.y,  // i
		q1.w * q2.y - q1.x * q2.z + q1.y * q2.w + q1.z * q2.x,  // j
		q1.w * q2.z + q1.x * q2.y - q1.y * q2.x + q1.z * q2.w,  // k
		q1.w * q2.w - q1.x * q2.x - q1.y * q2.y - q1.z * q2.z   // w
	);

	return result;
}