#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class ILayerOld; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 11:25:15 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// Layers
		/// </summary>
		public interface class ILayers
		{


			#pragma region Methods

			/// <summary>
			/// Default add layer overload.  Displays an open file dialog
			/// </summary>
			/// <returns>An array of <c>TopoGraphicxGIS.Interfaces.Layer</c> objects.</returns>
			array<ILayerOld^> ^Add();

			/// <summary>
			/// Adds a layer by filename.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(String ^Filename);

			/// <summary>
			/// Adds a layer by filename.  The layer name is also set.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(String ^Filename, String ^LayerName);

			/// <summary>
			/// Adds an <c>Image</c> layer to the TopoGraphicxGIS.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IImageData ^ImageObject);

			/// <summary>
			/// Adds an <c>Image</c> layer to the TopoGraphicxGIS with the specified layer name.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IImageData ^ImageObject, String ^LayerName);

			/// <summary>
			/// Adds a <c>FeatureSet</c> layer to the TopoGraphicxGIS.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IFeatureSet ^ShapefileObject);

			/// <summary>
			/// Adds a <c>FeatureSet</c> layer to the TopoGraphicxGIS with the specified layer name.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IFeatureSet ^ShapefileObject, String ^LayerName);

			/// <summary>
			/// Adds a <c>FeatureSet</c> layer to the TopoGraphicxGIS with the specified properties.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IFeatureSet ^ShapefileObject, String ^LayerName, int Color, int OutlineColor);

			/// <summary>
			/// Adds a <c>FeatureSet</c> layer to the TopoGraphicxGIS with the specified properties.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IFeatureSet ^ShapefileObject, String ^LayerName, int Color, int OutlineColor, int LineOrPointSize);

			/// <summary>
			/// Adds a <c>Raster</c> layer to the TopoGraphicxGIS.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IRaster ^GridObject);

			/// <summary>
			/// Adds a <c>Raster</c> layer to the TopoGraphicxGIS, with the specified coloring scheme.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IRaster ^GridObject, IRasterSymbolizer ^ColorScheme);

			/// <summary>
			/// Adds a <c>Raster</c> layer to the TopoGraphicxGIS with the specified layer name.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IRaster ^GridObject, String ^LayerName);

			/// <summary>
			/// Adds a <c>Rster</c> object to the TopoGraphicxGIS with the specified properties.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(IRaster ^GridObject, IRasterSymbolizer ^ColorScheme, String ^LayerName);

			/// <summary>
			/// Adds a layer by filename.  The layer name is also set, as well as the legend visibility.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			ILayerOld ^Add(String ^Filename, String ^LayerName, bool VisibleInLegend);

			/// <summary>
			/// Adds a layer to the map, optionally placing it above the currently selected layer (otherwise at top of layer list).
			/// </summary>
			/// <param name="Visible">Whether or not the layer is visible upon adding it</param>
			/// <param name="PlaceAboveCurrentlySelected">Whether the layer should be placed above currently selected layer, or at top of layer list.</param>
			/// <param name="Filename">The name of the file to add.</param>
			/// <param name="LayerName">The name of the layer, as displayed in the legend.</param>
			ILayerOld ^Add(String ^Filename, String ^LayerName, bool Visible, bool PlaceAboveCurrentlySelected);

			/// <summary>
			/// Removes all layers from the map.
			/// </summary>
			void Clear();

			/// <summary>
			/// Returns true if the layer handle specified belongs to a valid layer.  Drawing layers are not 
			/// considered normal layers so this function will not return consistent results if a drawing 
			/// layer is passed in.
			/// </summary>
			/// <param name="LayerHandle">Handle of the layer to check.</param>
			/// <returns>True if the layer handle is valid.  False otherwise.</returns>
			bool IsValidHandle(int LayerHandle);


			/// <summary>
			/// Moves a layer to another position and/or group.
			/// </summary>
			/// <param name="Handle">Handle of the layer to move.</param>
			/// <param name="NewPosition">New position in the target group.</param>
			/// <param name="TargetGroup">Group to move the layer to.</param>
			void MoveLayer(int Handle, int NewPosition, int TargetGroup);

			/// <summary>
			/// Rebuilds a grid layer using the specified <c>GridColorScheme</c>
			/// </summary>
			/// <param name="LayerHandle">Handle of the grid layer.</param>
			/// <param name="GridObject">Grid object corresponding to that layer handle.</param>
			/// <param name="ColorScheme">Coloring scheme to use when rebuilding.</param>
			/// <returns></returns>
			bool RebuildGridLayer(int LayerHandle, IRaster ^GridObject, IRasterSymbolizer ^ColorScheme);

			/// <summary>
			/// Removes the layer from the TopoGraphicxGIS.
			/// </summary>
			/// <param name="LayerHandle"></param>
			void Remove(int LayerHandle);


			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the current layer handle.
			/// </summary>
			property int CurrentLayer{int get(); void set(int value);}

			/// <summary>
			/// Finds a layer handle when given the global position of a layer.
			/// </summary>
			/// <param name="GlobalPosition">Position in the layers list, disregarding groups.</param>
			/// <returns>The handle of the layer at the specified position, or -1 if no layer is found there.</returns>
			int GetHandle(int GlobalPosition);

			/// <summary>
			/// Allows access to group properties in the legend.
			/// </summary>
			property List<IGroup^> ^Groups{List<IGroup^> ^get();}

			/// <summary>
			/// Returns the number of layers loaded in the TopoGraphicxGIS.  Drawing layers are not counted.
			/// </summary>
			property int NumLayers{int get();}

			/// <summary>
			/// Returns the layer object corresponding the the specified <c>LayerHandle</c>
			/// </summary>
			property ILayerOld ^default[int]{ILayerOld ^get(int LayerHandle);}


			#pragma endregion








		};
	}
}
