// PC build: the OpenGL ES 3.2 header the Thor runtime includes, on desktop
// OpenGL 4.3+ (compatibility profile; it takes the runtime's #version 300 es
// shaders). Functions come from pc/host/gl.cpp's loader. Generated list:
// add a function to pc/include/host/gl_functions.h.
#pragma once
#ifndef APIENTRY
#define APIENTRY __stdcall
#endif
#include <GL/glcorearb.h>
#define GL_PC_FUNCTION(name, type) extern "C" type pc_##name;
#include "gl_functions.h"
#undef GL_PC_FUNCTION
#define glActiveTexture pc_glActiveTexture
#define glAttachShader pc_glAttachShader
#define glBindAttribLocation pc_glBindAttribLocation
#define glBindBuffer pc_glBindBuffer
#define glBindBufferBase pc_glBindBufferBase
#define glGetUniformBlockIndex pc_glGetUniformBlockIndex
#define glUniformBlockBinding pc_glUniformBlockBinding
#define glBindFramebuffer pc_glBindFramebuffer
#define glBindRenderbuffer pc_glBindRenderbuffer
#define glBindTexture pc_glBindTexture
#define glBindVertexArray pc_glBindVertexArray
#define glBlendColor pc_glBlendColor
#define glBlendEquation pc_glBlendEquation
#define glBlendFunc pc_glBlendFunc
#define glBlendFuncSeparate pc_glBlendFuncSeparate
#define glBlitFramebuffer pc_glBlitFramebuffer
#define glBufferData pc_glBufferData
#define glBufferSubData pc_glBufferSubData
#define glCheckFramebufferStatus pc_glCheckFramebufferStatus
#define glClear pc_glClear
#define glClearBufferfv pc_glClearBufferfv
#define glClearColor pc_glClearColor
#define glClearDepth pc_glClearDepth
#define glClearDepthf pc_glClearDepthf
#define glClearStencil pc_glClearStencil
#define glColorMask pc_glColorMask
#define glCompileShader pc_glCompileShader
#define glCopyImageSubData pc_glCopyImageSubData
#define glCreateProgram pc_glCreateProgram
#define glCreateShader pc_glCreateShader
#define glDeleteBuffers pc_glDeleteBuffers
#define glDeleteFramebuffers pc_glDeleteFramebuffers
#define glDeleteProgram pc_glDeleteProgram
#define glDeleteRenderbuffers pc_glDeleteRenderbuffers
#define glDeleteShader pc_glDeleteShader
#define glDeleteTextures pc_glDeleteTextures
#define glDeleteVertexArrays pc_glDeleteVertexArrays
#define glDepthFunc pc_glDepthFunc
#define glDepthMask pc_glDepthMask
#define glDepthRangef pc_glDepthRangef
#define glDetachShader pc_glDetachShader
#define glDisable pc_glDisable
#define glDisableVertexAttribArray pc_glDisableVertexAttribArray
#define glDrawArrays pc_glDrawArrays
#define glDrawBuffer pc_glDrawBuffer
#define glDrawBuffers pc_glDrawBuffers
#define glEnable pc_glEnable
#define glEnableVertexAttribArray pc_glEnableVertexAttribArray
#define glFinish pc_glFinish
#define glFlush pc_glFlush
#define glFramebufferRenderbuffer pc_glFramebufferRenderbuffer
#define glFramebufferTexture2D pc_glFramebufferTexture2D
#define glFramebufferTextureLayer pc_glFramebufferTextureLayer
#define glGenBuffers pc_glGenBuffers
#define glGenFramebuffers pc_glGenFramebuffers
#define glGenRenderbuffers pc_glGenRenderbuffers
#define glGenTextures pc_glGenTextures
#define glGenVertexArrays pc_glGenVertexArrays
#define glGenerateMipmap pc_glGenerateMipmap
#define glGetAttribLocation pc_glGetAttribLocation
#define glGetError pc_glGetError
#define glGetIntegerv pc_glGetIntegerv
#define glGetProgramInfoLog pc_glGetProgramInfoLog
#define glGetProgramiv pc_glGetProgramiv
#define glGetShaderInfoLog pc_glGetShaderInfoLog
#define glGetShaderiv pc_glGetShaderiv
#define glGetString pc_glGetString
#define glGetUniformLocation pc_glGetUniformLocation
#define glInvalidateFramebuffer pc_glInvalidateFramebuffer
#define glIsEnabled pc_glIsEnabled
#define glLinkProgram pc_glLinkProgram
#define glPixelStorei pc_glPixelStorei
#define glPolygonOffset pc_glPolygonOffset
#define glReadBuffer pc_glReadBuffer
#define glReadPixels pc_glReadPixels
#define glRenderbufferStorage pc_glRenderbufferStorage
#define glRenderbufferStorageMultisample pc_glRenderbufferStorageMultisample
#define glScissor pc_glScissor
#define glShaderSource pc_glShaderSource
#define glStencilFunc pc_glStencilFunc
#define glStencilMask pc_glStencilMask
#define glStencilOp pc_glStencilOp
#define glTexImage2D pc_glTexImage2D
#define glTexParameterf pc_glTexParameterf
#define glTexParameteri pc_glTexParameteri
#define glTexStorage2D pc_glTexStorage2D
#define glTexSubImage2D pc_glTexSubImage2D
#define glUniform1f pc_glUniform1f
#define glUniform1fv pc_glUniform1fv
#define glUniform1i pc_glUniform1i
#define glUniform1iv pc_glUniform1iv
#define glUniform2f pc_glUniform2f
#define glUniform2fv pc_glUniform2fv
#define glUniform2i pc_glUniform2i
#define glUniform3f pc_glUniform3f
#define glUniform3fv pc_glUniform3fv
#define glUniform4f pc_glUniform4f
#define glUniform4fv pc_glUniform4fv
#define glUniform4i pc_glUniform4i
#define glUniformMatrix4fv pc_glUniformMatrix4fv
#define glUseProgram pc_glUseProgram
#define glVertexAttribPointer pc_glVertexAttribPointer
#define glViewport pc_glViewport
