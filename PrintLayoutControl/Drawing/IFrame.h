#pragma once
#include "/TopoGraphicxGIS20/Components/Legend/IGroup.h"
#include "/TopoGraphicxGIS20/Geometries/Envelope.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class EnvelopeArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// This interface stores a single extent window describing a view, and also contains
		/// the list of all the layers associated with that view.  The layers are ordered.
		/// </summary>
		public interface class IFrame : IGroup
		{
			#pragma region Events

			/// <summary>
			/// Occurs when some items should no longer render, and the map needs a refresh.
			/// </summary>
			event EventHandler ^UpdateMap;

			/// <summary>
			/// Occurs after zooming to a specific location on the map and causes a camera recent.
			/// </summary>
			event EventHandler<EnvelopeArgs^> ^ExtentsChanged;



			#pragma endregion


			#pragma region Methods


			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Drawing layers are tracked separately, and do not appear in the legend.
			/// </summary>
			property List<ILayer^> ^DrawingLayers{List<ILayer^> ^get(); void set(List<ILayer^> ^value);}

			/// <summary>
			/// Gets or sets the currently active layer.  
			/// </summary>
			property ILayer ^SelectedLayer{ILayer ^get();}

			/// <summary>
			/// Controls the smoothing mode.  Default or None will have faster performance
			/// at the cost of quality.
			/// </summary>
			property SmoothingMode ^SmoothingMode{System::Drawing::Drawing2D::SmoothingMode ^get(); 
			void set(System::Drawing::Drawing2D::SmoothingMode ^value);}

			/// <summary>
			/// This describes the current viewing extents.  Changing this will change the data
			/// that appears when the data frame renders itself.
			/// </summary>
			property Geometries::Envelope ^Extents
			{
				Geometries::Envelope ^get();
			    void set(Geometries::Envelope ^value);
			}

			/// <summary>
			/// The view extents describes the central, viewable portion of the frame, which is 1/3 the width and height of the whole frame
			/// </summary>
			property Geometries::Envelope ^ViewExtents{Geometries::Envelope ^get();}




			#pragma endregion


		};
	}
}
