#pragma once

#include "IPictureSymbol.h"
#include "OutlinedSymbol.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class Descriptor; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 4:28:29 PM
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
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PictureSymbol
		/// </summary>
		public ref class PictureSymbol : OutlinedSymbol, IPictureSymbol
		{
			#pragma region Private Variables


		private:
			Image ^_image;
			Image ^_original; // Non-transparent version
			String ^_imageFilename;
			float _opacity = 0;
			bool _disposed = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PictureSymbol
			/// </summary>
		public:
			PictureSymbol();

			/// <summary>
			/// Creates a new instance of a PictureSymbol from the specified image
			/// </summary>
			/// <param name="image">The image to use when creating the symbol</param>
			PictureSymbol(Image ^image);

			/// <summary>
			/// Creates a new instance of a PictureSymbol from the specified image.
			/// The larger dimension from the image will be adjusted to fit the size,
			/// while the smaller dimension will be kept proportional.
			/// </summary>
			/// <param name="image">The image to use for this symbol</param>
			/// <param name="size">The double size to use for the larger of the two dimensions of the image.</param>
			PictureSymbol(Image ^image, double size);

			/// <summary>
			/// Creates a new instance of a PictureSymbol from the specified icon
			/// </summary>
			/// <param name="icon">The icon to use when creating this symbol</param>
			PictureSymbol(Icon ^icon);

			/// <summary>
			/// Creates a new PictureSymbol given an existing imageData object.
			/// </summary>
			/// <param name="imageData">The imageData object to use.</param>
			PictureSymbol(IImageData ^imageData);

			#pragma endregion

			#pragma region Methods



			virtual void SetColor(Color ^color) override;


			/// <summary>
			/// Disposes the current images
			/// </summary>
			~PictureSymbol();



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// This is set to true when the dispose method is called.
			/// This will be set to false again if the image is set after that.
			/// </summary>
			property bool IsDisposed
			{
				bool get();
				void set(bool value);
			}


			/// <summary>
			/// Gets or sets the image to use when the PictureMode is set to Image
			/// </summary>
			[XmlIgnore]
			property Image ^Image
			{
				virtual Image ^get() sealed;
				virtual void set(Image ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the string image filename to use
			/// </summary>
			[Serialize("ImageFilename")]
			property String ^ImageFilename
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the opacity for this image.  Setting this will automatically change the image in memory.
			/// </summary>
			[Serialize("Opacity")]
			property float Opacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}



			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// This helps the copy process by preparing the internal variables AFTER memberwiseclone has created this
			/// 
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(Descriptor ^copy) override;

			/// <summary>
			/// OnDraw
			/// </summary>
			/// <param name="g">Graphics object</param>
			/// <param name="scaleSize">The double scale Size</param>
			virtual void OnDraw(Graphics ^g, double scaleSize) override;

			/// <summary>
			/// We can randomize the opacity
			/// </summary>
			/// <param name="generator"></param>
			virtual void OnRandomize(Random ^generator) override;



			/// <summary>
			/// Overrideable functions for handling the basic disposal of image classes in this object.
			/// </summary>
			virtual void OnDisposing();

			#pragma endregion

		private:
			static Image ^MakeTransparent(Image ^image, float opacity);
		};
	}
}
