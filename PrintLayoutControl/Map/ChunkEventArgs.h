#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/25/2008 11:46:40 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// ChunkEventArgs
		/// </summary>
		public ref class ChunkEventArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			int _currentChunk = 0;
			int _numChunks = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ChunkEventArgs
			/// </summary>
		public:
			ChunkEventArgs(int inCurrentChunk, int inNumChunks);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the current chunk for this event
			/// </summary>
			property int CurrentChunk
			{
				int get();
			protected:
				void set(int value);
			}

			/// <summary>
			/// Gets the number of chunks
			/// </summary>
			property int NumChunks
			{
				int get();
			protected:
				void set(int value);
			}

			#pragma endregion



		};
	}
}
