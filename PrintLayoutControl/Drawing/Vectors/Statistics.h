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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/27/2009 9:08:11 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Statistics
		/// </summary>
		public ref class Statistics
		{
			#pragma region Private Variables

		private:
			int _count = 0;
			double _maximum = 0;
			double _mean = 0;
			double _median = 0;
			double _minimum = 0;
			double _std = 0;
			double _sum = 0;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Statistics
			/// </summary>
		public:
			Statistics();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// resets all statistics to 0.
			/// </summary>
			void Clear();

			/// <summary>
			/// Calculates the statistics for the specified values
			/// </summary>
			/// <param name="values"></param>
			void Calculate(List<double> ^values);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the integer count of the values
			/// </summary>
			property int Count
			{
				int get();
			protected:
				void set(int value);
			}

			/// <summary>
			/// Gets the highest value
			/// </summary>
			property double Maximum
			{
				double get();
			protected:
				void set(double value);
			}

			/// <summary>
			/// Gets the average value
			/// </summary>
			property double Mean
			{
				double get();
			protected:
				void set(double value);
			}

			/// <summary>
			/// Gets the middle value, or the average of the two middle values
			/// </summary>
			property double Median
			{
				double get();
			protected:
				void set(double value);
			}

			/// <summary>
			/// Gets the minimum value
			/// </summary>
			property double Minimum
			{
				double get();
			protected:
				void set(double value);
			}

			/// <summary>
			/// Gets the standard deviation
			/// </summary>
			property double StandardDeviation
			{
				double get();
			protected:
				void set(double value);
			}

			/// <summary>
			/// Gets the sum of the values.
			/// </summary>
			property double Sum
			{
				double get();
			protected:
				void set(double value);
			}




			#pragma endregion



		};
	}
}
