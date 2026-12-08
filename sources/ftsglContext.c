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

	if (NULL == context || NULL == context->cbfn_key.fun)
		return ;
	((t_ftsglKeyFunc)context->cbfn_key.fun)(context->cbfn_key.arg, key, scancode, action, mods);
	return ;
}

static void	window_close_callback(GLFWwindow *window)
{
	t_ftsglContext	*context = glfwGetWindowUserPointer(window);

	if (NULL == context || NULL == context->cbfn_window_close.fun)
		return ;
	((t_ftsglWindowcloseFunc)context->cbfn_window_close.fun)(context->cbfn_window_close.arg);
	return ;
}

static void	window_frame_buffer_size_callback(GLFWwindow *window, int w, int h)
{
	t_ftsglContext	*context = glfwGetWindowUserPointer(window);

	if (NULL == context || NULL == context->cbfn_frame_buffer_size.fun)
		return ;
	((t_ftsglFramebuffersizeFunc)context->cbfn_frame_buffer_size.fun)(context->cbfn_frame_buffer_size.arg, w, h);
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
		if (context->cbfn_update.fun)
			((t_ftsglFrameUpdateFunc)context->cbfn_update.fun)(context->cbfn_update.arg);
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

void	ftsglSetFrameUpdateCallback(t_ftsglContext *context, t_ftsglFrameUpdateFunc func, void *arg)
{
	if (NULL == context)
		return ;
	context->cbfn_update.fun = func;
	context->cbfn_update.arg = arg;
	return ;
}

void	ftsglSetKeyCallback(t_ftsglContext *context, t_ftsglKeyFunc func, void *arg)
{
	if (NULL == context)
		return ;
	context->cbfn_key.fun = func;
	context->cbfn_key.arg = arg;
	return ;
}

void	ftsglSetWindowCloseCallback(t_ftsglContext *context, t_ftsglWindowcloseFunc func, void *arg)
{
	if (NULL == context)
		return ;
	context->cbfn_window_close.fun = func;
	context->cbfn_window_close.arg = arg;
	return ;
}

void	ftsglSetFrameBufferSizeCallback(t_ftsglContext *context, t_ftsglFramebuffersizeFunc func, void *arg)
{
	if (NULL == context)
		return ;
	context->cbfn_frame_buffer_size.fun = func;
	context->cbfn_frame_buffer_size.arg = arg;
	return ;
}
