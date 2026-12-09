#include "ftsglBufferObject.h"

t_ftsglBufferObject	ftsglBufferObjectGen(GLenum type, GLsizeiptr size, GLenum usage)
{
	t_ftsglBufferObject	buffer;

	buffer.type = type;
	buffer.capacity = size;
	buffer.size = 0;
	buffer.data = malloc(size);
	if (NULL == buffer.data)
		return ((t_ftsglBufferObject){0});
	glGenBuffers(1, &buffer.addr);
	ftsglBufferObjectBind(&buffer);
	glBufferData(buffer.type, size, NULL, usage);
	ftsglBufferObjectUnbind(&buffer);
	return (buffer);
}

t_ftsglBufferObject	*ftsglBufferObjectDataAdd(t_ftsglBufferObject *buffer, GLsizeiptr size, const void *data)
{
	if (NULL == buffer)
		return (NULL);
	if (buffer->size + size > buffer->capacity)
		return (NULL);
	memCopy(buffer->data + buffer->size, data, size);
	buffer->size += size;
	return (buffer);
}

t_ftsglBufferObject	*ftsglBufferObjectDataUpdate(t_ftsglBufferObject *buffer, GLsizeiptr offset, GLsizeiptr size, const void *data)
{
	if (NULL == buffer)
		return (NULL);
	if (offset + size > buffer->capacity)
		return (buffer);
	memCopy(buffer->data + offset, data, size);
	ftsglBufferObjectBind(buffer);
	glBufferSubData(buffer->type, offset, size, data);
	ftsglBufferObjectUnbind(buffer);
	return (buffer);
}

t_ftsglBufferObject	*ftsglBufferObjectSync(t_ftsglBufferObject *buffer)
{
	if (NULL == buffer)
		return (NULL);
	ftsglBufferObjectBind(buffer);
	glBufferSubData(buffer->type, 0, buffer->size, buffer->data);
	ftsglBufferObjectUnbind(buffer);
	return (buffer);
}

t_ftsglBufferObject	*ftsglBufferObjectBind(t_ftsglBufferObject *buffer)
{
	if (NULL == buffer)
		return (NULL);
	glBindBuffer(buffer->type, buffer->addr);
	return (buffer);
}

t_ftsglBufferObject	*ftsglBufferObjectUnbind(t_ftsglBufferObject *buffer)
{
	GLint	bind_addr;
	GLenum	pname;

	if (NULL == buffer)
		return (NULL);
	switch (buffer->type)
	{
		case GL_ARRAY_BUFFER:
			pname = GL_ARRAY_BUFFER_BINDING;
			break;
		case GL_ELEMENT_ARRAY_BUFFER:
			pname = GL_ELEMENT_ARRAY_BUFFER_BINDING;
			break;
		default:
			pname = GL_NONE;
	}
	glGetIntegerv(pname, &bind_addr);
	if ((GLuint)bind_addr != buffer->addr)
		return (NULL);
	glBindBuffer(buffer->type, 0);
	return (buffer);
}

void	ftsglBufferObjectDestroy(t_ftsglBufferObject *buffer)
{
	if (NULL == buffer)
		return ;
	free(buffer->data);
	glDeleteBuffers(1, &buffer->addr);
	buffer->addr = 0;
	return ;
}
