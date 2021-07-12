#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/4/2008 4:36:35 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// A Draw Window is a special type of envelope that supports some basic transformations
		/// </summary>
		public ref class DrawWindow : Envelope
		{
			#pragma region Private Variables

		private:
			IEnvelope ^_geographicView;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DrawWindow, making the assumption that the map is in Geographic coordinates of decimal degrees
			/// </summary>
		public:
			DrawWindow();

			/// <summary>
			/// Creates a new draw window with the specified coordinates
			/// </summary>
			/// <param name="x1">The first x-value.</param>
			/// <param name="x2">The second x-value.</param>
			/// <param name="y1">The first y-value.</param>
			/// <param name="y2">The second y-value.</param>
			/// <param name="z1">The first z-value.</param>
			/// <param name="z2">The second z-value.</param>
			DrawWindow(double x1, double x2, double y1, double y2, double z1, double z2);

			/// <summary>
			/// Constructs a new DrawWindow based on the specified IEnvelope.  The envelope becomes
			/// the GeographicView for this DrawWindow.
			/// </summary>
			/// <param name="env"></param>
			DrawWindow(IEnvelope ^env);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Replaces the inherited Envelope copy in order to create a copy of the DrawWindow instead
			/// </summary>
			/// <returns></returns>
			DrawWindow ^Copy() new;

			/// <summary>
			/// Replaces the inherited clone in order to make a copy of the DrawWindow
			/// </summary>
			/// <returns></returns>
			Object ^Clone() new;

			/// <summary>
			/// Converts two dimensions of the specified coordinate into a two dimensional System.Drawing.PointF
			/// </summary>
			/// <param name="inX"></param>
			/// <param name="inY"></param>
			/// <returns>A System.Drawing.PointF</returns>
			PointF ^ProjToDrawWindow(double inX, double inY);


			/// <summary>
			/// Converts two dimensions of the specified coordinate into a two dimensional System.Drawing.PointF
			/// </summary>
			/// <param name="inCoord">Any valid ICoordinate</param>
			/// <returns>A System.Drawing.PointF</returns>
			PointF ^ProjToDrawWindow(Coordinate ^inCoord);


			/// <summary>
			/// Converts two dimensions of the specified coordinate into a two dimensional System.Drawing.PointF.
			/// </summary>
			/// <param name="inCoords"></param>
			/// <returns></returns>
			array<PointF^> ^ProjToDrawWindow(List<Coordinate^> ^inCoords);

			/// <summary>
			/// Converts a PointF from the draw window back into the double precision data coordinate.
			/// </summary>
			/// <param name="inPoint"></param>
			/// <returns></returns>
			Coordinate ^DrawWindowToProj(PointF ^inPoint);

			/// <summary>
			/// Converts an Array of PointF values from the draw window back into the double precision data coordinates.
			/// There will be uncertainty based on how zoomed in you are.
			/// </summary>
			/// <param name="inPoints"></param>
			/// <returns></returns>
			List<Coordinate^> ^DrawWindowToProj(array<PointF^> ^inPoints);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="env"></param>
			/// <returns></returns>
			RectangleF ^ProjToDrawWindow(IEnvelope ^env);

			/// <summary>
			/// Calculates a geographic envelope from the specified window in the DrawWindow coordinates.
			/// </summary>
			/// <param name="window"></param>
			/// <returns></returns>
			IEnvelope ^DrawWindowToProj(RectangleF ^window);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// This is the the current extent of the map in geographic coordinates.
			/// </summary>
			property IEnvelope ^GeographicView
			{
				virtual IEnvelope ^get();
				virtual void set(IEnvelope ^value);
			}

			/// <summary>
			/// This calculates the DrawWindowView from the GeographicView
			/// </summary>
			virtual RectangleF ^GetDrawWindowView();

			/// <summary>
			/// Retrieves the MinX value of the GeographicView, in DrawWindow coordinates
			/// </summary>
			property RectangleF ^View
			{
				RectangleF ^get();
			}

			#pragma endregion



		};
	}
}
