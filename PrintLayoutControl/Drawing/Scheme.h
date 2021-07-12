#pragma once

#include "LegendItem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class EditorSettings; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Statistics; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Break; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ICategory; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/11/2009 10:08:43 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;


namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// DrawingScheme
		/// </summary>
		public ref class Scheme abstract : LegendItem
		{
			#pragma region Private Variables

		private:
			TopoGraphicxGIS::Drawing::EditorSettings ^_editorSettings;
			TopoGraphicxGIS::Drawing::Statistics ^_statistics;
			List<Break^> ^_breaks; // A temporary list for helping construction of schemes.
			List<double> ^_values;

			#pragma endregion

			/// <summary>
			/// Breaks for value ranges
			/// </summary>
		protected:
			ref class Break
			{
			public:
				Break();
				Break(String ^name);
				String ^Name;
				Nullable<double> Maximum;
			};



			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DrawingScheme
			/// </summary>
		protected:
			Scheme();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates the category using a random fill color
			/// </summary>
			/// <param name="fillColor">The base color to use for creating the category</param>
			/// <param name="size">For points this is the larger dimension, for lines this is the largest width</param>
			/// <returns>A new IFeatureCategory that matches the type of this scheme</returns>
		public:
			virtual ICategory ^CreateNewCategory(Color ^fillColor, double size);

			/// <summary>
			/// Draws the regular symbolizer for the specified cateogry to the specified graphics 
			/// surface in the specified bounding rectangle.
			/// </summary>
			/// <param name="index">The integer index of the feature to draw.</param>
			/// <param name="g">The System.Drawing.Graphics object to draw to</param>
			/// <param name="bounds">The rectangular bounds to draw in</param>
			virtual void DrawCategory(int index, Graphics ^g, Rectangle ^bounds) abstract;

			/// <summary>
			/// Adds a new scheme, assuming that the new scheme is the correct type.
			/// </summary>
			/// <param name="category">The category to add</param>
			virtual void AddCategory(ICategory ^category) abstract;


			/// <summary>
			/// Reduces the index value of the specified category by 1 by
			/// exchaning it with the category before it.  If there is no
			/// category before it, then this does nothing.
			/// </summary>
			/// <param name="category">The category to decrease the index of</param>
			virtual bool DecreaseCategoryIndex(ICategory ^category) abstract;

			/// <summary>
			/// Removes the specified category
			/// </summary>
			/// <param name="category">The category to insert</param>
			virtual void RemoveCategory(ICategory ^category) abstract;

			/// <summary>
			/// Inserts the category at the specified index
			/// </summary>
			/// <param name="index">The integer index where the category should be inserted</param>
			/// <param name="category">The category to insert</param>
			virtual void InsertCategory(int index, ICategory ^category) abstract;

			/// <summary>
			/// Re-orders the specified member by attempting to exchange it with the next higher
			/// index category.  If there is no higher index, this does nothing.
			/// </summary>
			/// <param name="category">The category to increase the index of</param>
			virtual bool IncreaseCategoryIndex(ICategory ^category) abstract;


			/// <summary>
			/// Suspends the category events
			/// </summary>
			virtual void SuspendEvents() abstract;


			/// <summary>
			/// Resumes the category events
			/// </summary>
			virtual void ResumeEvents() abstract;


			/// <summary>
			/// Clears the categories
			/// </summary>
			virtual void ClearCategories() abstract;

		protected:
			void CreateBreakCategories();

			/// <summary>
			/// THe defaul
			/// </summary>
			/// <param name="count"></param>
			/// <returns></returns>
			virtual List<double> ^GetSizeSet(int count);

			/// <summary>
			/// Creates a list of generated colors according to the convention
			/// specified in the EditorSettings.
			/// </summary>
			/// <param name="count">The integer count of the number of colors to create.</param>
			/// <returns>The list of colors created.</returns>
			List<Color^> ^GetColorSet(int count);

			/// <summary>
			/// Uses the settings on this scheme to create a random category.
			/// </summary>
			/// <returns>A new ICategory</returns>
		public:
			virtual ICategory ^CreateRandomCategory() abstract;


			/// <summary>
			/// Creates the colors in the case where the color range controls are not being used.
			/// This can be overriddend for handling special cases like ponit and line symbolizers
			/// that should be using the template colors.
			/// </summary>
			/// <param name="count">The integer count to use</param>
			/// <returns></returns>
		protected:
			virtual List<Color^> ^GetDefaultColors(int count);

			/// <summary>
			/// The default behavior for creating ramp colors is to create colors in the mid-range for
			/// both lightness and saturation, but to have the full range of hue
			/// </summary>
			/// <param name="numColors"></param>
			/// <returns></returns>
		private:
			static List<Color^> ^CreateUnboundedRampColors(int numColors);


			static List<Color^> ^CreateUnboundedRandomColors(int numColors);


			List<Color^> ^CreateRandomColors(int numColors);

			/// <summary>
			/// Creates a random color, but accepts a given random class instead of creating a new one.
			/// </summary>
			/// <param name="rnd"></param>
			/// <returns></returns>
		protected:
			Color ^CreateRandomColor(Random ^rnd);

		private:
			static List<Color^> ^CreateRampColors(int numColors, Color ^startColor, Color ^endColor);

			/// <summary>
			/// Applies the snapping rule directly to the categories, based on the most recently
			/// collected set of values, and the current VectorEditorSettings.
			/// </summary>
		public:
			void ApplySnapping(ICategory ^category);


			/// <summary>
			/// Uses the currently calculated Values in order to calculate a list of breaks
			/// that have equal separations.
			/// </summary>
			/// <param name="count"></param>
			/// <returns></returns>
		protected:
			List<Break^> ^GetEqualBreaks(int count);


			/// <summary>
			/// Applies the snapping type to the given breaks
			/// </summary>
			void ApplyBreakSnapping();

			/// <summary>
			/// Searches the list and returns the nearest value in the list to the specified value.
			/// </summary>
			/// <param name="value"></param>
			/// <param name="values"></param>
			/// <returns></returns>
		private:
			static double NearestValue(double value, List<double> ^values);

			static double SigFig(double value, int numFigures);

			/// <summary>
			/// Attempts to create the specified number of breaks with equal numbers of members in each.
			/// </summary>
			/// <param name="count">The integer count.</param>
			/// <returns>A list of breaks.</returns>
		protected:
			List<Break^> ^GetQuantileBreaks(int count);

			static void SetBreakNames(IList<Break^> ^breaks);

		private:
			static List<Color^> ^CreateRampColors(int numColors, float minSat, float minLight, int minHue, float maxSat, float maxLight, int maxHue, int hueShift, int minAlpha, int maxAlpha);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the editor settings that control how this scheme operates.
			/// </summary>
		public:
			property TopoGraphicxGIS::Drawing::EditorSettings ^EditorSettings
			{
				TopoGraphicxGIS::Drawing::EditorSettings ^get();
				void set(TopoGraphicxGIS::Drawing::EditorSettings ^value);
			}


			/// <summary>
			/// This is cached until a GetValues call is made, at which time the statistics will
			/// be re-calculated from the values.
			/// </summary>
			property TopoGraphicxGIS::Drawing::Statistics ^Statistics
			{
				TopoGraphicxGIS::Drawing::Statistics ^get();
			protected:
				void set(TopoGraphicxGIS::Drawing::Statistics ^value);
			}

			/// <summary>
			/// Gets or sets the list of breaks for this scheme
			/// </summary>
		protected:
			property List<Break^> ^Breaks
			{
				List<Break^> ^get();
				void set(List<Break^> ^value);
			}

			/// <summary>
			/// Gets the current list of values calculated in the case of numeric breaks.
			/// This includes only members that are not excluded by the exclude expression,
			/// and have a valid numeric value.
			/// </summary>
		public:
			property List<double> ^Values
			{
				List<double> ^get();
			protected:
				void set(List<double> ^value);
			}


			#pragma endregion



		};
	}
}
