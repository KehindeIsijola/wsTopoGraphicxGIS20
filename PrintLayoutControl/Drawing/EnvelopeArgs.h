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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/1/2008 2:00:57 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// EnvelopeArgs
		/// </summary>
		public ref class EnvelopeArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			IEnvelope ^_envelope;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of EnvelopeArgs
			/// </summary>
		public:
			EnvelopeArgs(IEnvelope ^inEnvelope);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets the envelope specific to this event.
			/// </summary>
			property IEnvelope ^Envelope
			{
				IEnvelope ^get();
			protected:
				void set(IEnvelope ^value);
			}


			#pragma endregion



		};
	}
}
