#pragma once

#include <FFGLSDK.h>

namespace containment
{
/**
    The GL state this plugin changes, captured so it can be put back.

    Lifted from vectrix, which lifted it from `resolume-scopes`' `Scopes.cpp`
    unchanged, because the requirement is unchanged: FFGL requires the context to be returned in a
    default state, and Resolume renders the rest of the composition with
    whatever it finds. A plugin that leaves additive blending on is a plugin
    that makes the *next* effect in the chain look broken, which is where the
    bug report will come from.

    What it saves is everything this plugin's passes touch: the viewport,
    clear colour, blend, depth / cull / scissor, the program, the vertex array
    and array buffer, the draw and read framebuffers, pixel pack / unpack
    alignment, the active unit and the 2D texture on each of the first 16
    units. Containment's own additions over vectrix's: the program, the
    framebuffers, the alignments and the texture units (`cttest --state`
    dirties all of them, a texture on every unit and unit 3 active, and
    compares after an allocating frame and two more).

    `ScopedGLState` is the only addition. The renderer has several early
    returns -- a buffer that would not allocate, a shader that did not compile,
    a sample count of one -- and every one of them has to put the state back.
    Doing that by hand at each `return` is how one of them ends up missing it.
*/
struct SavedGLState
{
	/// Texture units whose 2D binding is saved: every unit a pass of this
	/// plugin binds (the update pass binds fifteen), and GL 4.1's minimum.
	static constexpr int kSavedUnits = 16;

	GLint viewport[ 4 ];
	GLboolean blend;
	GLint blendSrcRGB;
	GLint blendDstRGB;
	GLint blendSrcAlpha;
	GLint blendDstAlpha;
	GLboolean programPointSize;
	GLfloat clearColour[ 4 ];
	GLboolean depthTest;
	GLboolean cullFace;
	GLboolean scissorTest;
	GLint vertexArray;
	GLint arrayBuffer;
	GLint activeTexture;
	GLint textures[ kSavedUnits ];
	GLint program;
	GLint drawFramebuffer;
	GLint readFramebuffer;
	GLint packAlignment;
	GLint unpackAlignment;

	void Capture()
	{
		glGetIntegerv( GL_VIEWPORT, viewport );
		//The clear colour is state too, and the passes clear their buffers
		//with their own. A host that clears with its colour after we return
		//would otherwise clear to ours -- and an offline harness never sees
		//it, because it sets its own before every frame.
		glGetFloatv( GL_COLOR_CLEAR_VALUE, clearColour );
		//FFGL promises the host hands over default state, but these three
		//would silently eat geometry if one did not: a depth test rejects
		//overlapping triangles at the same depth, culling drops the ones a
		//fold turns over, a scissor clips a pass. Off for our passes, and
		//put back as found.
		depthTest   = glIsEnabled( GL_DEPTH_TEST );
		cullFace    = glIsEnabled( GL_CULL_FACE );
		scissorTest = glIsEnabled( GL_SCISSOR_TEST );
		blend = glIsEnabled( GL_BLEND );
		glGetIntegerv( GL_BLEND_SRC_RGB, &blendSrcRGB );
		glGetIntegerv( GL_BLEND_DST_RGB, &blendDstRGB );
		glGetIntegerv( GL_BLEND_SRC_ALPHA, &blendSrcAlpha );
		glGetIntegerv( GL_BLEND_DST_ALPHA, &blendDstAlpha );
		programPointSize = glIsEnabled( GL_PROGRAM_POINT_SIZE );
		glGetIntegerv( GL_VERTEX_ARRAY_BINDING, &vertexArray );
		glGetIntegerv( GL_ARRAY_BUFFER_BINDING, &arrayBuffer );
		//The program and the framebuffers are put back as found, not to 0
		//and not to HostFBO: the passes leave program 0 bound, and binding
		//GL_FRAMEBUFFER for the composite moves the READ framebuffer too.
		glGetIntegerv( GL_CURRENT_PROGRAM, &program );
		glGetIntegerv( GL_DRAW_FRAMEBUFFER_BINDING, &drawFramebuffer );
		glGetIntegerv( GL_READ_FRAMEBUFFER_BINDING, &readFramebuffer );
		glGetIntegerv( GL_PACK_ALIGNMENT, &packAlignment );
		glGetIntegerv( GL_UNPACK_ALIGNMENT, &unpackAlignment );
		//Every unit's texture. The passes unbind what they bound to 0, not to
		//the host's, and an allocation sizes its texture under the SDK's
		//Scoped2DTextureBinding, which clears whichever unit is active.
		glGetIntegerv( GL_ACTIVE_TEXTURE, &activeTexture );
		for( int unit = 0; unit < kSavedUnits; ++unit )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
			glGetIntegerv( GL_TEXTURE_BINDING_2D, &textures[ unit ] );
		}
		//Our work starts on unit 0, one of the units put back, rather than on
		//whichever unit the host left active.
		glActiveTexture( GL_TEXTURE0 );
	}

	void Restore() const
	{
		for( int unit = kSavedUnits - 1; unit >= 0; --unit )
		{
			glActiveTexture( static_cast< GLenum >( GL_TEXTURE0 + unit ) );
			glBindTexture( GL_TEXTURE_2D, static_cast< GLuint >( textures[ unit ] ) );
		}
		glActiveTexture( static_cast< GLenum >( activeTexture ) );
		glUseProgram( static_cast< GLuint >( program ) );
		glBindFramebuffer( GL_DRAW_FRAMEBUFFER, static_cast< GLuint >( drawFramebuffer ) );
		glBindFramebuffer( GL_READ_FRAMEBUFFER, static_cast< GLuint >( readFramebuffer ) );
		glPixelStorei( GL_PACK_ALIGNMENT, packAlignment );
		glPixelStorei( GL_UNPACK_ALIGNMENT, unpackAlignment );
		glViewport( viewport[ 0 ], viewport[ 1 ], viewport[ 2 ], viewport[ 3 ] );
		glClearColor( clearColour[ 0 ], clearColour[ 1 ], clearColour[ 2 ], clearColour[ 3 ] );
		if( depthTest )
			glEnable( GL_DEPTH_TEST );
		if( cullFace )
			glEnable( GL_CULL_FACE );
		if( scissorTest )
			glEnable( GL_SCISSOR_TEST );
		glBlendFuncSeparate( blendSrcRGB, blendDstRGB, blendSrcAlpha, blendDstAlpha );
		if( blend )
			glEnable( GL_BLEND );
		else
			glDisable( GL_BLEND );
		if( programPointSize )
			glEnable( GL_PROGRAM_POINT_SIZE );
		else
			glDisable( GL_PROGRAM_POINT_SIZE );
		//Put back the host's, not 0: a host that keeps a vertex array bound
		//across plugin calls would otherwise find it gone.
		glBindVertexArray( static_cast< GLuint >( vertexArray ) );
		glBindBuffer( GL_ARRAY_BUFFER, static_cast< GLuint >( arrayBuffer ) );
	}
};

/// Capture on the way in, restore on the way out, whichever way out it is.
struct ScopedGLState
{
	SavedGLState saved;

	ScopedGLState()
	{
		saved.Capture();
		glDisable( GL_DEPTH_TEST );
		glDisable( GL_CULL_FACE );
		glDisable( GL_SCISSOR_TEST );
	}
	~ScopedGLState()
	{
		saved.Restore();
	}

	ScopedGLState( const ScopedGLState& ) = delete;
	ScopedGLState& operator=( const ScopedGLState& ) = delete;
};

} // namespace containment
