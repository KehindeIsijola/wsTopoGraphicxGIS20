#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class EnvelopeArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class FeatureLayerSelectionEventArgs; } }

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
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// Constructor
		/// </summary>
		generic<typename T> where T : ILayer
		public interface class ILayerEventList : IChangeEventList<T>
		{
			#pragma region Events



			/// <summary>
			/// Occurs when a layer is added to this item.
			/// </summary>
			event EventHandler<LayerEventArgs^> ^LayerAdded;


			/// <summary>
			/// Occurs when one of the layers in this collection changes visibility.
			/// </summary>
			event EventHandler ^LayerVisibleChanged;

			/// <summary>
			/// Zooms to a layer
			/// </summary>
			event EventHandler<EnvelopeArgs^> ^ZoomToLayer;

			/// <summary>
			/// Occurs immediately after the layer is selected.
			/// </summary>
			event EventHandler<LayerEventArgs^> ^LayerSelected;

			/// <summary>
			/// Occurs when the selection on a feature layer changes.
			/// </summary>
			event EventHandler<FeatureLayerSelectionEventArgs^> ^SelectionChanging;

			/// <summary>
			/// Occurs after the selection has been updated for all the layers.
			/// </summary>
			event EventHandler ^SelectionChanged;

			#pragma endregion

			#pragma region Methods




			/// <summary>
			/// Gets the number of members in this collection
			/// </summary>
			property int Count{int get();}

			/// <summary>
			/// This simply tells the collection that the implicit this implementation should be the Layer version
			/// </summary>
			/// <param name="index"></param>
			/// <returns></returns>
			property T default[int]{T get(int index); void set(int index, T value);}


			/// <summary>
			/// When you get an enumerator you get a layer enumerator implicitly
			/// </summary>
			/// <returns>An IEnumerator of the type T</returns>
			System::Collections::Generic::IEnumerator<T> ^GetEnumerator();


			/// <summary>
			/// Selects the layer to use for tools or operations that act on a single layer.
			/// </summary>
			/// <param name="index">The integer index indicating the layer to select in this collection.</param>
			void SelectLayer(int index);


			#pragma endregion 




		};
	}
}
