#pragma once

#include "../Layer.h"
#include "IImageLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IImageSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/25/2008 2:46:23 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// GeoImageLayer
		/// </summary>
		public ref class ImageLayer : Layer, IImageLayer
		{


			#pragma region Private Variables

		private:
			IImageSymbolizer ^_symbolizer;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the ImageLayer by opening the specified filename
			/// </summary>
			/// <param name="filename"></param>
		public:
			ImageLayer(String ^filename);

			/// <summary>
			/// Creates a new instance of the ImageLayer by opening the specified filename, relaying progress to the
			/// specified handler, and automatically adds the new layer to the specified container.
			/// </summary>
			/// <param name="filename">The filename to open</param>
			/// <param name="progressHandler">A ProgressHandler that can receive progress updates</param>
			/// <param name="container">The layer list that should contain this image layer</param>
			ImageLayer(String ^filename, IProgressHandler ^progressHandler, ICollection<ILayer^> ^container);

			/// <summary>
			/// Creates a new instance of the image layer by opening the specified filename and relaying progress to the specified handler.
			/// </summary>
			/// <param name="filename">The filename to open</param>
			/// <param name="progressHandler">The progressHandler</param>
			ImageLayer(String ^filename, IProgressHandler ^progressHandler);

			/// <summary>
			/// Creates a new instance of GeoImageLayer
			/// </summary>
			ImageLayer(IImageData ^baseImage);

			/// <summary>
			/// Creates a new instance of a GeoImageLayer
			/// </summary>
			/// <param name="baseImage">The image to draw as a layer</param>
			/// <param name="container">The Layers collection that keeps track of the image layer</param>
			ImageLayer(IImageData ^baseImage, ICollection<ILayer^> ^container);

		private:
			void Configure();

			#pragma endregion

			/// <summary>
			/// Gets or sets the underlying data for this object
			/// </summary>
		public:
			property IImageData ^DataSet
			{
				virtual IImageData ^get() sealed new;
				virtual void set(IImageData ^value) sealed new;
			}

			/// <summary>
			/// Gets the geographic bounding envelope for the image
			/// </summary>
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get() override;
			protected:
				virtual void set(IEnvelope ^value) override;
			}

			/// <summary>
			/// Gets or sets a class that has some basic parameters that control how the image layer
			/// is drawn.
			/// </summary>
			property IImageSymbolizer ^Symbolizer
			{
				virtual IImageSymbolizer ^get() sealed;
				virtual void set(IImageSymbolizer ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the image being drawn by this layer
			/// </summary>
			property IImageData ^Image
			{
				virtual IImageData ^get() sealed;
				virtual void set(IImageData ^value) sealed;
			}


		};
	}
}
