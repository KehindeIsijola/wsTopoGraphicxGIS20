#include "ChunkEventArgs.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		ChunkEventArgs::ChunkEventArgs(int inCurrentChunk, int inNumChunks)
		{
			_currentChunk = inCurrentChunk;
			_numChunks = inNumChunks;
		}

		int ChunkEventArgs::CurrentChunk::get()
		{
			return _currentChunk;
		}

		void ChunkEventArgs::CurrentChunk::set(int value)
		{
			_currentChunk = value;
		}

		int ChunkEventArgs::NumChunks::get()
		{
			return _numChunks;
		}

		void ChunkEventArgs::NumChunks::set(int value)
		{
			_numChunks = value;
		}
	}
}
