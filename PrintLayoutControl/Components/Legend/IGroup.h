#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 2:18:42 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Group
		/// </summary>
		public interface class IGroup : ILayer, ISelectable
		{



			#pragma region Methods



			/// <summary>
			/// Returns a snapshot image of this group
			/// </summary>
			/// <param name="imgWidth">Width in pixels of the returned image (height is determined by the number of layers in the group)</param>
			/// <returns>Bitmap of the group and sublayers (expanded)</returns>
			Bitmap ^Legend_SnapShot(int imgWidth);



			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets the integer handle for this group
			/// </summary>
			property int Handle{int get();}

			/// <summary>
			/// Gets or sets the icon
			/// </summary>
			property Image ^Icon{Image ^get(); void set(Image ^value);}



			/// <summary>
			/// Gets the layer handle of the specified layer
			/// </summary>
			/// <param name="PositionInGroup">0 based index into list of layers</param>
			/// <returns>Layer's handle on success, -1 on failure</returns>
			int LayerHandle(int PositionInGroup);



			/// <summary>
			/// gets or sets the list of layers.
			/// </summary>
			property ILayerCollection ^Layers{ILayerCollection ^get();}

			/// <summary>
			/// Gets the integer count of layers.  This can also be accessed through Layers.Count.
			/// </summary>
			property int LayerCount{int get();}

			/// <summary>
			/// Gets or sets the visibility of the layers within this group.
			/// Note: When reading this property, it returns true if any layer is visible within
			/// this group
			/// </summary>
			property bool LayersVisible{bool get(); void set(bool value);}

			/// <summary>
			/// Gets the legend that this group belongs to... regardless of how deep the item is.
			/// </summary>
			property ILegend ^Legend{ILegend ^get();}


			/// <summary>
			/// Gets the parent group of this group. 
			/// </summary>
			property IGroup ^ParentGroup{IGroup ^get();}


			/// <summary>
			/// gets or sets the locked property, which prevents the user from changing the visual state 
			/// except layer by layer
			/// </summary>
			property bool StateLocked{bool get(); void set(bool value);}

			#pragma endregion









		};
	}
}
