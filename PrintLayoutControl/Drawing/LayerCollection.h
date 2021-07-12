#pragma once

using namespace System;

#include "ILayerCollection.h"
#include "LayerEventList.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
//namespace TopoGraphicxGIS { namespace Drawing { ref class IFrame; } }
//namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }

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
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in September, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// This extends the ChangeEventList by providing methods that allow access by an object Key, and will pass 
		/// </summary>
		public ref class LayerCollection : LayerEventList<ILayer^>, ILayerCollection
		{


			#pragma region Private Variables

		private:
			IFrame ^_mapFrame;
			ILayer ^_selectedLayer;
			IGroup ^_parentGroup;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new blank instance of a MapLayer collection.  This is especially useful
			/// for tracking layers that can draw themselves.  This does not concern itself with
			/// view extents like a dataframe, but rather is a grouping of layers that is itself
			/// also an IMapLayer.
			/// </summary>
		public:
			LayerCollection(IFrame ^containerFrame);

			/// <summary>
			/// Creates a new layer collection where the parent group is different from the
			/// map frame.
			/// </summary>
			/// <param name="frame"></param>
			/// <param name="parent"></param>
			LayerCollection(IFrame ^frame, IGroup ^parent);

			/// <summary>
			/// Creates a LayerCollection that is not confined in a MapFrame
			/// </summary>
			LayerCollection();



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Occurs when wiring events
			/// </summary>
			/// <param name="item"></param>
		protected:
			virtual void OnInclude(ILayer ^item) override;
			/// <summary>
			/// Occurs when unwiring events
			/// </summary>
			/// <param name="item"></param>
			virtual void OnExclude(ILayer ^item) override;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the current count.
			/// </summary>
		public:
			property int Count
			{
				virtual int get() sealed new;
			}

			/// <summary>
			/// Gets the map frame of this layer collection
			/// </summary>
			property IFrame ^MapFrame
			{
				virtual IFrame ^get() sealed;
				// not sure I want to try to implement set.  That would force me to change the _mapFrame property on all the layers?
				// Maybe layers don't acces
			protected:
				virtual void set(IFrame ^value) sealed;
			}

			/// <summary>
			/// Gets the currently selected layer in this collection.
			/// </summary>
		public:
			property ILayer ^SelectedLayer
			{
				virtual ILayer ^get() sealed;
				virtual void set(ILayer ^value) sealed;
			}






			#pragma endregion


			#pragma region IList<ILegendItem> Members

			/// <summary>
			/// Gets the index of the specified item in this collection if it is a layer
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			int IndexOf(ILegendItem ^item);

			/// <summary>
			/// Inserts the specified item into this collection if it is a layer
			/// </summary>
			/// <param name="index"></param>
			/// <param name="item"></param>
			void Insert(int index, ILegendItem ^item);




			/// <summary>
			/// Gets or sets the ParentGroup for this layer collection, even if that parent group
			/// is not actually a map frame.
			/// </summary>
			property IGroup ^ParentGroup
			{
				virtual IGroup ^get() sealed;
			protected:
				virtual void set(IGroup ^value) sealed;
			}


			#pragma endregion



			#pragma region IChangeEventList<ILegendItem> Members

			/// <summary>
			/// Adds a range of values
			/// </summary>
			/// <param name="collection"></param>
			void AddRange(Generic::IEnumerable<ILegendItem^> ^collection);

			#pragma endregion

			#pragma region ICopyList<ILegendItem> Members


			/// <summary>
			/// Given a base name, this increments a number for appending
			/// if the name already exists in the collection.
			/// </summary>
			/// <param name="baseName">The string base name to start with</param>
			/// <returns>The base name modified by a number making it unique in the collection</returns>
			virtual String ^UnusedName(String ^baseName) sealed;


			#pragma endregion
		};
	}
}
