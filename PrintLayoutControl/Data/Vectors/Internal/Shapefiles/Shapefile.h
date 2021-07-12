#pragma once

#include "../../FeatureSet.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class ShapefileHeader; } }
namespace TopoGraphicxGIS { namespace Data { ref class AttributeTable; } }
namespace TopoGraphicxGIS { namespace Data { ref class IFeature; } }
namespace TopoGraphicxGIS { namespace Data { ref class ShapeHeader; } }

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
// The Original Code is TopoGraphicxGIS
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in January, 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Projections;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// This is a generic shapefile that is inherited by other specific shapefile types. 
		/// </summary>
		public ref class Shapefile : FeatureSet
		{
			#pragma region Private Variables

			// Stores extents and some very basic info common to all shapefiles
		private:
			ShapefileHeader ^_header;
			int _bufferSize = 1; // The buffer is approximately how much memory in bytes will be loaded at any one time
			AttributeTable ^_attributeTable;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// When creating a new shapefile, this simply prevents the basic values from being null.
			/// </summary>
		public:
			Shapefile();

			/// <summary>
			/// Creates a new shapefile that has a specific feature type
			/// </summary>
			/// <param name="featureType"></param>
		protected:
			Shapefile(FeatureTypes ^featureType);

			/// <summary>
			/// Creates a new instance of a shapefile based on a filename
			/// </summary>
			/// <param name="filename"></param>
			Shapefile(String ^filename);


		private:
			void Configure();

			#pragma endregion



			/// <summary>
			/// The buffer size is an integer value in bytes specifying how large a piece of memory can be used at any one time.
			/// Reading and writing from the disk is faster when done all at once.  The larger this number the more effective
			/// the disk management, but the more ram will be required (and the more likely to trip an out of memory error).
			/// </summary>
		public:
			property int BufferSize
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// This re-directs the DataTable to work with the attribute table instead.
			/// </summary>
			property DataTable ^DataTable
			{
				virtual DataTable ^get() override;
			protected:
				virtual void set(DataTable ^value) override;
			}

			/// <summary>
			/// This makes the assumption that the organization of the feature list has not 
			/// changed since loading the attribute content.
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		private:
			void AttributeTableAttributesFilled(Object ^sender, EventArgs ^e);


			/// <summary>
			/// A general header structure that stores some basic information about the shapefile.
			/// </summary>
		public:
			property ShapefileHeader ^Header
			{
				ShapefileHeader ^get();
				void set(ShapefileHeader ^value);
			}


			/// <summary>
			/// This will use this object to open a shapefile, but launches an open file dialog for the user
			/// to select the file to open.
			/// </summary>
			/// <returns>A new Shapefile created from the file chosen by the open file dialog.</returns>
			static Shapefile ^OpenFile();

			/// <summary>
			/// This will return the correct shapefile type by reading the filename.
			/// </summary>
			/// <param name="filename">A string specifying the file with the extension .shp to open.</param>
			/// <returns>A correct shapefile object which is exclusively for reading the .shp data</returns>
			static Shapefile ^OpenFile(String ^filename);


			/// <summary>
			/// This will return the correct shapefile type by reading the filename.
			/// </summary>
			/// <param name="filename">A string specifying the file with the extension .shp to open.</param>
			/// <param name="progressHandler">recieves progress messages and overrides the ProgressHandler on the DataManager.DefaultDataManager</param>
			/// <returns>A correct shapefile object which is exclusively for reading the .shp data</returns>
			static Shapefile ^OpenFile(String ^filename, IProgressHandler ^progressHandler);

			/// <summary>
			/// Gets or sets the attribute table used by this shapefile.
			/// </summary>
			property AttributeTable ^Attributes
			{
				AttributeTable ^get();
				void set(AttributeTable ^value);
			}

			virtual List<IFeature^> ^SelectByAttribute(String ^filterExpression) override;


			/// <summary>
			/// reads the attributes from the specified attribute table.
			/// </summary>
			virtual void FillAttributes() override;

			/// <summary>
			/// Sets up the feature lookup, if it has not been already.
			/// </summary>
		private:
			void SetupFeatureLookup();




			/// <summary>
			/// This doesn't rewrite the entire header or erase the existing content.  This simply replaces the file length
			/// in the file with the new file length.  This is generally because we want to write the header first,
			/// but don't know the total length of a new file until cycling through the entire file.  It is easier, therefore
			/// to update the length after editing.
			/// </summary>
			/// <param name="filename">A string filename</param>
			/// <param name="length">The integer length of the file in 16-bit words</param>
		public:
			static void WriteFileLength(String ^filename, int length);



			/// <summary>
			/// Reads 4 bytes from the specified byte array starting with offset.  
			/// If IsBigEndian = true, then this flips the order of the byte values.
			/// </summary>
			/// <param name="value">An array of bytes that is at least 4 bytes in length from the startIndex</param>
			/// <param name="startIndex">A 0 based integer index where the double value begins</param>
			/// <param name="isLittleEndian">If this is true, then the order of the bytes is reversed before being converted to a double</param>
			/// <returns>A double created from reading the byte array</returns>
			static int ToInt(array<Byte> ^value, int %startIndex, bool isLittleEndian);

			/// <summary>
			/// Reads 8 bytes from the specified byte array starting with offset.  
			/// If IsBigEndian = true, then this flips the order of the byte values.
			/// </summary>
			/// <param name="value">An array of bytes that is at least 8 bytes in length from the startIndex</param>
			/// <param name="startIndex">A 0 based integer index where the double value begins</param>
			/// <param name="isLittleEndian">If this is true, then the order of the bytes is reversed before being converted to a double</param>
			/// <returns>A double created from reading the byte array</returns>
			static double ToDouble(array<Byte> ^value, int %startIndex, bool isLittleEndian);

			/// <summary>
			/// Converts the double value into bytes and inserts them starting at startIndex into the destArray
			/// </summary>
			/// <param name="destArray">A byte array where the values should be written</param>
			/// <param name="startIndex">The starting index where the values should be inserted</param>
			/// <param name="value">The double value to convert</param>
			/// <param name="isLittleEndian">Specifies whether the value should be written as big or little endian</param>
			static void WriteBytes(array<Byte> ^destArray, int startIndex, double value, bool isLittleEndian);

			/// <summary>
			/// Converts the double value into bytes and inserts them starting at startIndex into the destArray.
			/// This will correct this system's natural byte order to reflect what is required to match the 
			/// shapefiles specification.
			/// </summary>
			/// <param name="destArray">A byte array where the values should be written</param>
			/// <param name="startIndex">The starting index where the values should be inserted</param>
			/// <param name="value">The integer value to convert</param>
			/// <param name="isLittleEndian">Specifies whether the value should be written as big or little endian</param>
			static void WriteBytes(array<Byte> ^destArray, int startIndex, int value, bool isLittleEndian);


			/// <summary>
			/// Reads the entire index file in order to get a breakdown of how shapes are broken up.
			/// </summary>
			/// <param name="filename">A string filename of the .shx file to read.</param>
			/// <returns>A List of ShapeHeaders that give offsets and lengths so that reading can be optimized</returns>
			List<ShapeHeader> ^ReadIndexFile(String ^filename);

			/// <summary>
			/// Ensures that the attribute table will have information that matches the current table of attribute information
			/// </summary>
			void UpdateAttributes();

			/// <summary>
			/// This uses the filename of this shapefile to read the prj file of the same name
			/// and stores the result in the Projection class.
			/// </summary>
			void ReadProjection();

			/// <summary>
			/// Automatically uses the filename of this shapefile to save the projection
			/// </summary>
			void SaveProjection();

		};
	}
}
