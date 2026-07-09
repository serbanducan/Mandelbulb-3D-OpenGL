#include <GL/glew.h>

class VAO {

public:
	GLuint ID;
	VAO();

	void LinkVBO(GLuint layout, GLuint numComponents, GLenum type, int stride, void* offset);
	void Bind();
	void Unbind();
	void Delete();

};