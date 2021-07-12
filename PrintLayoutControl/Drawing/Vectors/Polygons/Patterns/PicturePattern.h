#pragma once

using namespace System;

#include "IPicturePattern.h"
#include "Pattern.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class Position2D; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/21/2009 9:24:14 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PicturePattern
		/// </summary>
		public ref class PicturePattern : Pattern, IPicturePattern
		{
			#pragma region Private Variables

		private:
			Image ^_picture;
			String ^_pictureFilename;
			double _angle = 0;
			Position2D ^_scale;
			WrapMode ^_wrapMode;
			String ^_dialogFilter;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PicturePattern
			/// </summary>
		public:
			PicturePattern();

			/// <summary>
			/// Creates a new PicturePattern with the specified image
			/// </summary>
			/// <param name="picture">The picture to draw</param>
			/// <param name="wrap">The way to wrap the picture</param>
			/// <param name="angle">The angle to rotate the image</param>
			PicturePattern(Image ^picture, WrapMode ^wrap, double angle);



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Opens the specified image or icon file to a local copy.  Icons are converted into bitmaps.
			/// </summary>
			/// <param name="filename">The string filename to open.</param>
			virtual void Open(String ^filename) sealed;


			/// <summary>
			/// Disposes the image picture for this PicturePattern.
			/// </summary>
			virtual ~PicturePattern();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the angle for the texture in degrees.
			/// </summary>
			[Serialize("Angle")]
			property double Angle
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets the string dialog filter that represents the supported picture file formats.
			/// </summary>
			property String ^DialogFilter
			{
				virtual String ^get() sealed;
			protected:
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the image to use as a repeating texture
			/// </summary>
			property Image ^Picture
			{
				virtual Image ^get() sealed;
				virtual void set(Image ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the picture filename.  Setting this will load the picture.
			/// </summary>
			[Serialize("PictureFilename")]
			property String ^PictureFilename
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a multiplier that should be multiplied against the width and height of the
			/// picture before it is used as a texture in pixel coordinates.
			/// </summary>
			[Serialize("Scale")]
			property Position2D ^Scale
			{
				virtual Position2D ^get() sealed;
				virtual void set(Position2D ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the wrap mode.
			/// </summary>
			[Serialize("WrapMode")]
			property WrapMode ^WrapMode
			{
				virtual WrapMode ^get() sealed;
				virtual void set(WrapMode ^value) sealed;
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Instructs the drawing code to fill the specified path with the specified image.
			/// </summary>
			/// <param name="g">The System.Drawing.Graphics device to draw to</param>
			/// <param name="gp">The System.Drawing.Drawing2D.GraphicsPath to fill</param>
			virtual void FillPath(Graphics ^g, GraphicsPath ^gp) override;

			#pragma endregion




		};
	}
}
