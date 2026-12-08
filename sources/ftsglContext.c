#include <stdio.h>
#include <stdlib.h>
#include "ftsglContext.h"

static void	error_callback(int error, const char *description)
{
	fprintf(stderr, "Error %d : %s\n", error, description);
	return ;
}

static void	key_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
	t_ftsglContext	*context = glfwGetWindowUserPointer(window);

	if (NULL == context)
		return ;
	context->key_func(context, key, scancode, action, mods);
	return ;
}

static void	window_close_callback(GLFWwindow *window)
{
	t_ftsglContext	*context = glfwGetWindowUserPointer(window);

	if (NULL == context)
		return ;
	context->window_close_func(context);
	return ;
}

static void	window_frame_buffer_size_callback(GLFWwindow *window, int w, int h)
{
	t_ftsglContext	*context = glfwGetWindowUserPointer(window);

	if (NULL == context)
		return ;
	context->frame_buffer_size_func(context, w, h);
	if (w == 0 || h == 0)
		return ;
	glViewport(0, 0, w, h);
	return ;
}

t_ftsglContext	*ftsglContextInit(t_ftsglContextInfo info)
{
	t_ftsglContext	*context;

	context = malloc(sizeof(t_ftsglContext));
	if (NULL == context)
		return (NULL);
	glfwSetErrorCallback(error_callback);
	if (GLFW_FALSE == glfwInit())
		return (NULL);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	context->win = glfwCreateWindow(info.width, info.height, info.title, NULL, NULL);
	if (NULL == context->win)
	{
		ftsglContextDestroy(context);
		return (NULL);
	}
	int	maj = glfwGetWindowAttrib(context->win, GLFW_CONTEXT_VERSION_MAJOR);
	int	min = glfwGetWindowAttrib(context->win, GLFW_CONTEXT_VERSION_MINOR);
	printf("OpenGl version: %d.%d\n", maj, min);

	glfwSetWindowUserPointer(context->win, context);
	glfwSetKeyCallback(context->win, key_callback);
	glfwSetFramebufferSizeCallback(context->win, window_frame_buffer_size_callback);
	glfwSetWindowCloseCallback(context->win, window_close_callback);

	glfwMakeContextCurrent(context->win);
	glfwSwapInterval(0);

	glewExperimental = GL_TRUE;
	GLenum	glewStatus = glewInit();
	if (GLEW_OK != glewStatus && GLEW_ERROR_NO_GLX_DISPLAY != glewStatus)
	{
		printf("Error: %s\n", glewGetErrorString(glewStatus));
		ftsglContextDestroy(context);
		return (NULL);
	}
	return (context);
}

void	ftsglLoop(t_ftsglContext *context)
{
	if (NULL == context)
		return ;
	while(!glfwWindowShouldClose(context->win))
	{
		glfwPollEvents();
		if (context->update_func)
			context->update_func(context);
		glfwSwapBuffers(context->win);
	}
	return ;
}

void	ftsglContextDestroy(t_ftsglContext *context)
{
	if (NULL == context)
		return ;
	glfwDestroyWindow(context->win);
	glfwTerminate();
	free(context);
	return ;
}

void	ftsglSetFrameUpdateCallback(t_ftsglContext *context, t_ftsglFrameUpdateFunc fn)
{
	if (NULL == context)
		return ;
	context->update_func = fn;
	return ;
}

void	ftsglSetKeyCallback(t_ftsglContext *context, t_ftsglKeyFunc fn)
{
	if (NULL == context)
		return ;
	context->key_func = fn;
	return ;
}

void	ftsglSetWindowCloseCallback(t_ftsglContext *context, t_ftsglWindowcloseFunc fn)
{
	if (NULL == context)
		return ;
	context->window_close_func = fn;
	return ;
}

void	ftsglSetFrameBufferSizeCallback(t_ftsglContext *context, t_ftsglFramebuffersizeFunc fn)
{
	if (NULL == context)
		return ;
	context->frame_buffer_size_func = fn;
	return ;
}
