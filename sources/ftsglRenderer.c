# include <stdlib.h>
#include "ftsglRenderer.h"

t_ftsglRenderer	*ftsglRendererCreate(t_ftsglContext *context)
{
	GLsizeiptr		vertices_size;
	GLsizeiptr		elements_size;
	t_ftsglRenderer	*renderer;

	if (NULL == context)
		return (NULL);
	renderer = malloc(sizeof(t_ftsglRenderer));
	if (NULL == renderer)
		return (NULL);
	glfwGetWindowSize(context->win, &renderer->width, &renderer->height);
	if (0 == renderer->width || 0 == renderer->height)
	{
		free(renderer);
		return (NULL);
	}
	renderer->vao = ftsglVaoGen();
	ftsglVaoBind(&renderer->vao);
	vertices_size = renderer->width * renderer->height * sizeof(t_ftsglQuad);
	elements_size = renderer->width * renderer->height * 6 * sizeof(GLuint);
	renderer->vertexBuffer = ftsglBufferObjectGen(GL_ARRAY_BUFFER, vertices_size, GL_DYNAMIC_DRAW);
	renderer->elementBuffer = ftsglBufferObjectGen(GL_ELEMENT_ARRAY_BUFFER, elements_size, GL_STATIC_DRAW);

	const GLfloat	qw = 2.0f / (GLfloat)renderer->width;
	const GLfloat	qh = 2.0f / (GLfloat)renderer->height;
	for (GLint y = 0; y < renderer->height; ++y)
	{
		for (GLint x = 0; x < renderer->width; ++x)
		{
			const GLuint		index = y * renderer->width + x;
			const GLfloat		qx = x / (GLfloat)renderer->width * 2.0f - 1;
			const GLfloat		qy = y / (GLfloat)renderer->height * 2.0f - 1;
			const t_ftsglQuad	data = ftsglQuad(
				ftsglVec2f(qx, qy),
				ftsglVec2f(qx + qw, qy + qh),
				ftsglVec4f(0, 0, 0, 1.0f)
			);
			ftsglBufferObjectDataAdd(&renderer->vertexBuffer, sizeof(data), &data);

			const GLuint	elements[] = {
				(index * 4)+0, (index * 4)+1, (index * 4)+2,
				(index * 4)+1, (index * 4)+2, (index * 4)+3,
			};
			ftsglBufferObjectDataAdd(&renderer->elementBuffer, sizeof(elements), elements);
		}
	}

	ftsglBufferObjectSync(&renderer->vertexBuffer);
	ftsglBufferObjectSync(&renderer->elementBuffer);
	ftsglBufferObjectBind(&renderer->vertexBuffer);
	ftsglBufferObjectBind(&renderer->elementBuffer);

	t_ftsglShader			*shaders[] = {
		ftsglShaderLoad("shaders/vertex_shader.glsl", GL_VERTEX_SHADER),
		ftsglShaderLoad("shaders/fragment_shader.glsl", GL_FRAGMENT_SHADER)
	};

	renderer->program = ftsglProgramCreate(2, shaders, 0, "outColor");
	ftsglProgramAttributeAdd(renderer->program, "position", GL_FLOAT, 2, sizeof(GLfloat) * 6, 0);
	ftsglProgramAttributeAdd(renderer->program, "in_color", GL_FLOAT, 4, sizeof(GLfloat) * 6, (void *)(2 * sizeof(GLfloat)));

	ftsglVaoUnbind(&renderer->vao);
	ftsglBufferObjectUnbind(&renderer->vertexBuffer);
	ftsglBufferObjectUnbind(&renderer->elementBuffer);
	return (renderer);
}

t_ftsglRenderer	*ftsglRendererPresent(t_ftsglRenderer *renderer)
{
	if (NULL == renderer)
		return (NULL);
	ftsglVaoBind(&renderer->vao);
	ftsglProgramUse(renderer->program);
	glDrawElements(GL_TRIANGLES, (renderer->width * renderer->height) * 6, GL_UNSIGNED_INT, 0);
	ftsglVaoUnbind(&renderer->vao);
	return (renderer);
}

t_ftsglRenderer	*ftsglRendererSetPixelColor(t_ftsglRenderer *renderer, GLint x, GLint y, t_ftsglVec4f col)
{
	if (NULL == renderer)
		return (NULL);
	if (x < 0 || y < 0 || x >= renderer->width || y >= renderer->height)
		return (renderer);
	
	const GLint			ry = renderer->height - y - 1;
	const GLfloat		qw = 2.0f / (GLfloat)renderer->width;
	const GLfloat		qh = 2.0f / (GLfloat)renderer->height;
	const GLfloat		qx = x / (GLfloat)renderer->width * 2.0f - 1;
	const GLfloat		qy = ry / (GLfloat)renderer->height * 2.0f - 1;
	const t_ftsglVec4f	old = (((t_ftsglQuad *)renderer->vertexBuffer.data) + (ry * renderer->width + x))->a.col;
	const t_ftsglQuad	quad = ftsglQuad(
		ftsglVec2f(qx, qy),
		ftsglVec2f(qx + qw, qy + qh),
		ftsglColorMix4f(col, old)
	);
	ftsglBufferObjectDataUpdate(&renderer->vertexBuffer, (ry * renderer->width + x) * sizeof(quad), sizeof(quad), &quad);
	return (renderer);
}

t_ftsglRenderer	*ftsglRendererClear(t_ftsglRenderer *renderer, t_ftsglVec4f col)
{
	if (NULL == renderer)
		return (NULL);
	const GLfloat	qw = 2.0f / (GLfloat)renderer->width;
	const GLfloat	qh = 2.0f / (GLfloat)renderer->height;
	for (GLint y = 0; y < renderer->height; ++y)
	{
		for (GLint x = 0; x < renderer->width; ++x)
		{
			const GLfloat		qx = x / (GLfloat)renderer->width * 2.0f - 1;
			const GLfloat		qy = y / (GLfloat)renderer->height * 2.0f - 1;
			const t_ftsglVec4f	old = (((t_ftsglQuad *)renderer->vertexBuffer.data) + (y * renderer->width + x))->a.col;
			const t_ftsglQuad	quad = ftsglQuad(
				ftsglVec2f(qx, qy),
				ftsglVec2f(qx + qw, qy + qh),
				ftsglColorMix4f(col, old)
			);
			ftsglBufferObjectDataUpdate(&renderer->vertexBuffer, (y * renderer->width + x) * sizeof(quad), sizeof(quad), &quad);
		}
	}
	return (renderer);
}

t_ftsglRenderer	*ftsglRendererPutImage(t_ftsglRenderer *renderer, t_ftsglImage *image, int x, int y)
{
	if (NULL == renderer  || NULL == image || x < 0 || y < 0 || x >= renderer->width || y >= renderer->height)
		return (NULL);
	for (GLint py = 0; py < image->height; ++py)
	{
		for (GLint px = 0; px < image->width; ++px)
		{
			const unsigned char	*pixel = (unsigned char *)(image->pixels + (py * image->width + px) * image->channels);
			ftsglRendererSetPixelColor(renderer, x + px, y + py, ftsglVec4f(*pixel / 255.0f, *(pixel+1) / 255.0f, *(pixel+2) / 255.0f, *(pixel+3) / 255.0f));
		}
	}
	return (renderer);
}

void	ftsglRendererDestroy(t_ftsglRenderer *renderer)
{
	if (NULL == renderer)
		return ;
	ftsglProgramDestroy(renderer->program);
	ftsglBufferObjectDestroy(&renderer->elementBuffer);
	ftsglBufferObjectDestroy(&renderer->vertexBuffer);
	ftsglVaoDestroy(&renderer->vao);
	free(renderer);
	return ;
}
