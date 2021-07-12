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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/30/2008 12:40:38 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace GeoMap
	{

		/// <summary>
		/// GeoGraphics
		/// </summary>
		public ref class GeoGraphics
		{
			#pragma region Private Variables

		private:
			Graphics ^_device;
			int _stage = 0;
			int _chunk = 0;
			IEnvelope ^_envelope;
			IGeoMapFrame ^_mapFrame;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoGraphics
			/// </summary>
		public:
			GeoGraphics(Graphics ^inGraphics, IGeoMapFrame ^inMapFrame, Rectangle ^clipRectangle);

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// Draws the image so that width and height are calculated in coordinates
			/// </summary>
			/// <param name="img"></param>
			/// <param name="center"></param>
			/// <param name="width"></param>
			/// <param name="height"></param>
			virtual void DrawImage(Image ^img, ICoordinate ^center, double width, double height);

			/// <summary>
			/// Draws the image given the specified pixel size and central point
			/// </summary>
			/// <param name="img"></param>
			/// <param name="center"></param>
			/// <param name="size"></param>
			virtual void DrawImage(Image ^img, ICoordinate ^center, SizeF ^size);

			/// <summary>
			/// Draws the specified character at the specified geographic coordinate, adjusted to the specified size.
			/// </summary>
			/// <param name="character"></param>
			/// <param name="center"></param>
			/// <param name="size"></param>
			virtual void DrawCharacter(ICharacterSymbol ^character, ICoordinate ^center, SizeF ^size);

			/// <summary>
			/// Draws the character when scaled to geographic sizes.
			/// </summary>
			/// <param name="character"></param>
			/// <param name="center"></param>
			/// <param name="size"></param>
			virtual void DrawCharacter(ICharacterSymbol ^character, ICoordinate ^center, ISize ^size);

			/// <summary>
			/// Fills a rectangle based on the specified location, pixel size, and color
			/// </summary>
			/// <param name="center"></param>
			/// <param name="size"></param>
			/// <param name="color"></param>
			virtual void FillRectangle(ICoordinate ^center, SizeF ^size, Color ^color);

			/// <summary>
			/// Converts a single point location into an equivalent geographic coordinate
			/// </summary>
			/// <param name="position">The client coordiante relative to the map control</param>
			/// <returns>The geogrpahic ICoordinate interface</returns>
			ICoordinate ^PixelToProj(System::Drawing::Point ^position);

			/// <summary>
			/// Converts a rectangle in pixel coordinates relative to the map control into
			/// a geographic envelope.
			/// </summary>
			/// <param name="rect">The rectangle to convert</param>
			/// <returns>An IEnvelope interface</returns>
			IEnvelope ^PixelToProj(Rectangle ^rect);

			/// <summary>
			/// Converts a single geographic location into the equivalent point on the 
			/// screen relative to the top left corner of the map.
			/// </summary>
			/// <param name="location">The geographic position to transform</param>
			/// <returns>A System.Drawing.Point with the new location.</returns>
			System::Drawing::Point ^ProjToBuffer(ICoordinate ^location);

			/// <summary>
			/// Converts a single geographic envelope into an equivalent Rectangle
			/// as it would be drawn on the screen.
			/// </summary>
			/// <param name="env">The geographic IEnvelope</param>
			/// <returns>A System.Drawing.Rectangle</returns>
			Rectangle ^ProjToBuffer(IEnvelope ^env);


			/// <summary>
			/// Converts a single geographic location into the equivalent point on the 
			/// screen relative to the top left corner of the map.
			/// </summary>
			/// <param name="location">The geographic position to transform</param>
			/// <returns>A System.Drawing.Point with the new location.</returns>
			System::Drawing::Point ^ProjToPixel(ICoordinate ^location);

			/// <summary>
			/// Converts a single geographic envelope into an equivalent Rectangle
			/// as it would be drawn on the screen.
			/// </summary>
			/// <param name="env">The geographic IEnvelope</param>
			/// <returns>A System.Drawing.Rectangle</returns>
			Rectangle ^ProjToPixel(IEnvelope ^env);





			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the geographic domain to draw in the client rectangle
			/// </summary>
			property IEnvelope ^Envelope
			{
				IEnvelope ^get();
				void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets or sets the stage.  In cases like lines, it is desireable for an entire stage to be drawn
			/// before the next stage.  For example, borders need to be drawn before fill, and selections need
			/// to be drawn after the original content.
			/// </summary>
			property int Stage
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets an integer that represents the number of chunks.  Point layers are especially suited
			/// to being divided into chunks when they are especially numerous.  If the map is moved or changed,
			/// then the chunk will simply be reset.  Otherwise it will cycle to the next chunk.
			/// </summary>
			property int Chunk
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets a rectangle that shows the dimensions of the entire map frame in pixels.
			/// </summary>
			property Rectangle ^ClientRectangle
			{
				virtual Rectangle ^get();
			}

			/// <summary>
			/// Gets the map frame that drawing is being sent to
			/// </summary>
			property IGeoMapFrame ^MapFrame
			{
				IGeoMapFrame ^get();
			}


			#pragma endregion



		};
	}
}
