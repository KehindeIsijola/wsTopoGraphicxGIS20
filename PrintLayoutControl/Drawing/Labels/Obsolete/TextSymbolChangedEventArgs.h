#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabel; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/18/2008 10:04:28 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// MemberChangedEventArgs
		/// </summary>
		public ref class TextSymbolChangedEventArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			ILabel ^_label;
			ILabelSymbolizer ^_oldSymbolizer;
			ILabelSymbolizer ^_newSymbolizer;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of MemberChangedEventArgs
			/// </summary>
		public:
			TextSymbolChangedEventArgs(ILabel ^label, ILabelSymbolizer ^oldSymbolizer, ILabelSymbolizer ^newSymbolizer);

			#pragma endregion



			#pragma region Properties

			/// <summary>
			/// Gets the Label that was updated
			/// </summary>
			property ILabel ^Label
			{
				virtual ILabel ^get();
			protected:
				virtual void set(ILabel ^value);
			}

			/// <summary>
			/// Gets the previous symbolizer that this label no longer uses.
			/// </summary>
			property ILabelSymbolizer ^OldSymbolizer
			{
				virtual ILabelSymbolizer ^get();
			protected:
				virtual void set(ILabelSymbolizer ^value);
			}

			/// <summary>
			/// Gets the new symbolizer that this label now uses.
			/// </summary>
			property ILabelSymbolizer ^NewSymbolizer
			{
				virtual ILabelSymbolizer ^get();
				virtual void set(ILabelSymbolizer ^value);
			}


			#pragma endregion



		};
	}
}
