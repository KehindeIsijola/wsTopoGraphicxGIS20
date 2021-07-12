//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The core libraries for the MapWindow 6.0 project.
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
// The Original Code is MapWindow
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in January, 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using System;
using System.Collections.Generic;
using System.Data;
using MapWindow.Geometries;
using MapWindow.Main;
using MapWindow.Projections;

namespace MapWindow.Data
{
    /// <summary>
    /// This is a generic shapefile that is inherited by other specific shapefile types. 
    /// </summary>
    public class Shapefile: FeatureSet
    {
        #region Private Variables

        // Stores extents and some very basic info common to all shapefiles
        private ShapefileHeader _header;
        private int _bufferSize = 1; // The buffer is approximately how much memory in bytes will be loaded at any one time
        private AttributeTable _attributeTable;

        #endregion

        #region Constructors

        /// <summary>
        /// When creating a new shapefile, this simply prevents the basic values from being null.
        /// </summary>
        public Shapefile()
        {
            Configure();
        }

        /// <summary>
        /// Creates a new shapefile that has a specific feature type
        /// </summary>
        /// <param name="featureType"></param>
        protected Shapefile(FeatureTypes featureType) : base(featureType)
        {
        }

        /// <summary>
        /// Creates a new instance of a shapefile based on a filename
        /// </summary>
        /// <param name="filename"></param>
        protected Shapefile(string filename)
        {
            base.Filename = filename;
            Configure();
        }


        private void Configure()
        {
            Attributes = new AttributeTable();
            _header = new ShapefileHeader();
        }

        #endregion



        /// <summary>
        /// The buffer size is an integer value in bytes specifying how large a piece of memory can be used at any one time.
        /// Reading and writing from the disk is faster when done all at once.  The larger this number the more effective
        /// the disk management, but the more ram will be required (and the more likely to trip an out of memory error).
        /// </summary>
        public int BufferSize
        {
            get { return _bufferSize; }
            set { _bufferSize = value; }
        }

        /// <summary>
        /// This re-directs the DataTable to work with the attribute table instead.
        /// </summary>
        public override DataTable DataTable
        {
            get
            {
                return _attributeTable.Table;
                
            }
            protected set
            {
                _attributeTable.Table = value;
            }
        }

        /// <summary>
        /// This makes the assumption that the organization of the feature list has not 
        /// changed since loading the attribute content.
        /// </summary>
        /// <param name="sender"></param>
        /// <param name="e"></param>
        void AttributeTableAttributesFilled(object sender, EventArgs e)
        {
            for (int fid = 0; fid < Features.Count; fid++)
            {
                Features[fid].DataRow = _attributeTable.Table.Rows[fid];
            }
            SetupFeatureLookup();
        }


        /// <summary>
        /// A general header structure that stores some basic information about the shapefile.
        /// </summary>
        public ShapefileHeader Header
        {
            get { return _header; }
            set { _header = value; }
        }

        
        /// <summary>
        /// This will use this object to open a shapefile, but launches an open file dialog for the user
        /// to select the file to open.
        /// </summary>
        /// <returns>A new Shapefile created from the file chosen by the open file dialog.</returns>
        public new static Shapefile OpenFile()
        {
            System.Windows.Forms.OpenFileDialog ofd = new System.Windows.Forms.OpenFileDialog();
            ofd.Filter = "Shapefiles (*.shp) |*.shp|All Files|*.*";
            if (ofd.ShowDialog() != System.Windows.Forms.DialogResult.OK) return null;
            return OpenFile(ofd.FileName);
        }

        /// <summary>
        /// This will return the correct shapefile type by reading the filename.
        /// </summary>
        /// <param name="filename">A string specifying the file with the extension .shp to open.</param>
        /// <returns>A correct shapefile object which is exclusively for reading the .shp data</returns>
        public new static Shapefile OpenFile(string filename)
        {
            return OpenFile(filename, Components.DataManager.DefaultDataManager.ProgressHandler);
        }

       
        /// <summary>
        /// This will return the correct shapefile type by reading the filename.
        /// </summary>
        /// <param name="filename">A string specifying the file with the extension .shp to open.</param>
        /// <param name="progressHandler">recieves progress messages and overrides the ProgressHandler on the DataManager.DefaultDataManager</param>
        /// <returns>A correct shapefile object which is exclusively for reading the .shp data</returns>
        public new static Shapefile OpenFile(string filename, IProgressHandler progressHandler)
        {

            ShapefileHeader head = new ShapefileHeader();
            head.Open(filename);
            PointShapefile psf;
            LineShapefile lsf;
            PolygonShapefile pgsf;
            MultiPointShapefile mpsf;
            switch (head.ShapeType)
            {
                case ShapeTypes.MultiPatch:
                    throw new NotImplementedException("This shape type is not yet supported.");
                   // break;
                case ShapeTypes.MultiPoint:
                    mpsf = new MultiPointShapefile();
                    mpsf.Open(filename, progressHandler);
                    return mpsf;
                case ShapeTypes.MultiPointM:
                    mpsf = new MultiPointShapefile();
                    mpsf.Open(filename, progressHandler);
                    return mpsf;
                case ShapeTypes.MultiPointZ:
                    mpsf = new MultiPointShapefile();
                    mpsf.Open(filename, progressHandler);
                    return mpsf;
                case ShapeTypes.NullShape:
                    throw new NotImplementedException("This shape type is not yet supported.");
                  //  break;
                case ShapeTypes.Point:
                    
                    // Instantiate a new object to handle the point shapefile
                    psf = new PointShapefile();

                    // Open the geometric components of the data (but not the dbf components)
                    psf.Open(filename, progressHandler);

                    return psf;
                    
                   

                case ShapeTypes.PointM:
                    // Instantiate a new object to handle the point shapefile
                    psf = new PointShapefile();

                    // Open the geometric components of the data (but not the dbf components)
                    psf.Open(filename, progressHandler);

                    return psf;

                    

                case ShapeTypes.PointZ:

                    // Instantiate a new object to handle the point shapefile
                    psf = new PointShapefile();

                    // Open the geometric components of the data (but not the dbf components)
                    psf.Open(filename, progressHandler);

                    return psf;

                   

                case ShapeTypes.Polygon:
                    pgsf = new PolygonShapefile();
                    pgsf.Open(filename, progressHandler);
                    return pgsf;
                 
                case ShapeTypes.PolygonM:
                    pgsf = new PolygonShapefile();
                    pgsf.Open(filename, progressHandler);
                    return pgsf;

                case ShapeTypes.PolygonZ:
                    pgsf = new PolygonShapefile();
                    pgsf.Open(filename, progressHandler);
                    return pgsf;

                case ShapeTypes.PolyLine:
                    lsf = new LineShapefile();
                    lsf.Open(filename, progressHandler);
                    return lsf;

                case ShapeTypes.PolyLineM:
                    lsf = new LineShapefile();
                    lsf.Open(filename, progressHandler);
                    return lsf;

                case ShapeTypes.PolyLineZ:
                    lsf = new LineShapefile();
                    lsf.Open(filename, progressHandler);
                    return lsf;
            }
            
            
            return null;
        }

        /// <summary>
        /// Gets or sets the attribute table used by this shapefile.
        /// </summary>
        public AttributeTable Attributes
        {
            get { return _attributeTable; }
            set 
            { 
                _attributeTable = value;
                _attributeTable.AttributesFilled += AttributeTableAttributesFilled;
            }
        }

        public override List<IFeature> SelectByAttribute(string filterExpression)
        {
            if(!_attributeTable.AttributesPopulated)
            {
                _attributeTable.Fill(_attributeTable.NumRecords);
            }
            if(FeatureLookup == null || FeatureLookup.Count == 0)
            {
                SetupFeatureLookup();
            }
            return base.SelectByAttribute(filterExpression);
        }
        
       
        /// <summary>
        /// reads the attributes from the specified attribute table.
        /// </summary>
        public override void FillAttributes()
        {
            _attributeTable.Fill(Features.Count);
            DataTable = _attributeTable.Table;
            // Link the data rows to the vectors in this object
            
        }

        /// <summary>
        /// Sets up the feature lookup, if it has not been already.
        /// </summary>
        private void SetupFeatureLookup()
        {
            int i = 0;
            foreach (DataRow dr in _attributeTable.Table.Rows)
            {
                Features[i].DataRow = dr;
                if (FeatureLookup.ContainsKey(dr))
                {
                    FeatureLookup[dr] = Features[i];
                }
                else
                {
                    FeatureLookup.Add(dr, Features[i]);
                }

                i++;
            }
        }




        /// <summary>
        /// This doesn't rewrite the entire header or erase the existing content.  This simply replaces the file length
        /// in the file with the new file length.  This is generally because we want to write the header first,
        /// but don't know the total length of a new file until cycling through the entire file.  It is easier, therefore
        /// to update the length after editing.
        /// </summary>
        /// <param name="filename">A string filename</param>
        /// <param name="length">The integer length of the file in 16-bit words</param>
        public static void WriteFileLength(string filename, int length)
        {
            byte[] headerData = new byte[28];

            WriteBytes(headerData, 0, 9994, false);          //  Byte 0          File Code       9994        Integer     Big 
            // Bytes 4 - 20 are unused
            WriteBytes(headerData, 24, length, false);       //  Byte 24         File Length     File Length Integer     Big

            // Create a new file stream for a .SHP file
            System.IO.FileStream fs = new System.IO.FileStream(filename, System.IO.FileMode.Open);

            // Create a binary writer in order to write the byte values to the file
            System.IO.BinaryWriter bw = new System.IO.BinaryWriter(fs);
           
            // Actnaully write our byte array to the file
            bw.Write(headerData);

            // Close the file, which we are now finished writing the header to.
            bw.Close();

        }

     

        /// <summary>
        /// Reads 4 bytes from the specified byte array starting with offset.  
        /// If IsBigEndian = true, then this flips the order of the byte values.
        /// </summary>
        /// <param name="value">An array of bytes that is at least 4 bytes in length from the startIndex</param>
        /// <param name="startIndex">A 0 based integer index where the double value begins</param>
        /// <param name="isLittleEndian">If this is true, then the order of the bytes is reversed before being converted to a double</param>
        /// <returns>A double created from reading the byte array</returns>
        public static int ToInt(byte[] value, ref int startIndex, bool isLittleEndian)
        {
            // Some systems run BigEndian by default, others run little endian.
            // The parameter specifies the byte order that should exist on the file.
            // The BitConverter tells us what our system will do by default.
            if (isLittleEndian != BitConverter.IsLittleEndian)
            {
                // The byte order of the value to post doesn't match our system, so reverse the byte order.
                byte[] flipBytes = new byte[4];
                Array.Copy(value, startIndex, flipBytes, 0, 4);
                Array.Reverse(flipBytes);
                startIndex += 4;
                return BitConverter.ToInt32(flipBytes, 0);
            }
            startIndex += 4;
            return BitConverter.ToInt32(value, startIndex);
        }

        /// <summary>
        /// Reads 8 bytes from the specified byte array starting with offset.  
        /// If IsBigEndian = true, then this flips the order of the byte values.
        /// </summary>
        /// <param name="value">An array of bytes that is at least 8 bytes in length from the startIndex</param>
        /// <param name="startIndex">A 0 based integer index where the double value begins</param>
        /// <param name="isLittleEndian">If this is true, then the order of the bytes is reversed before being converted to a double</param>
        /// <returns>A double created from reading the byte array</returns>
        public static double ToDouble(byte[] value, ref int startIndex, bool isLittleEndian)
        {
            // Some systems run BigEndian by default, others run little endian.
            // The parameter specifies the byte order that should exist on the file.
            // The BitConverter tells us what our system will do by default.
            if (isLittleEndian != BitConverter.IsLittleEndian)
            {
                byte[] flipBytes = new byte[8];
                Array.Copy(value, startIndex, flipBytes, 0, 8);
                Array.Reverse(flipBytes);
                startIndex += 8;
                return BitConverter.ToDouble(flipBytes, 0);
            }
            startIndex += 8;
            return BitConverter.ToDouble(value, startIndex);
        }

        /// <summary>
        /// Converts the double value into bytes and inserts them starting at startIndex into the destArray
        /// </summary>
        /// <param name="destArray">A byte array where the values should be written</param>
        /// <param name="startIndex">The starting index where the values should be inserted</param>
        /// <param name="value">The double value to convert</param>
        /// <param name="isLittleEndian">Specifies whether the value should be written as big or little endian</param>
        public static void WriteBytes(byte[] destArray, int startIndex, double value, bool isLittleEndian)
        {
            // Some systems run BigEndian by default, others run little endian.
            // The parameter specifies the byte order that should exist on the file.
            // The BitConverter tells us what our system will do by default.
            if (isLittleEndian != BitConverter.IsLittleEndian)
            {
                
                byte[]  flipBytes = BitConverter.GetBytes(value);
                Array.Reverse(flipBytes);
                Array.Copy(flipBytes, 0, destArray, startIndex, 8);
            }
            else
            {
                byte[] flipBytes = BitConverter.GetBytes(value);
                Array.Copy(flipBytes, 0, destArray, startIndex, 8);
            }
        }

        /// <summary>
        /// Converts the double value into bytes and inserts them starting at startIndex into the destArray.
        /// This will correct this system's natural byte order to reflect what is required to match the 
        /// shapefiles specification.
        /// </summary>
        /// <param name="destArray">A byte array where the values should be written</param>
        /// <param name="startIndex">The starting index where the values should be inserted</param>
        /// <param name="value">The integer value to convert</param>
        /// <param name="isLittleEndian">Specifies whether the value should be written as big or little endian</param>
        public static void WriteBytes(byte[] destArray, int startIndex, int value, bool isLittleEndian)
        {
            // Some systems run BigEndian by default, others run little endian.
            // The parameter specifies the byte order that should exist on the file.
            // The BitConverter tells us what our system will do by default.
            if (isLittleEndian != BitConverter.IsLittleEndian)
            {
               
                byte[] flipBytes = BitConverter.GetBytes(value);
                Array.Reverse(flipBytes);
                Array.Copy(flipBytes, 0, destArray, startIndex, 4);
            }
            else
            {
                byte[] flipBytes = BitConverter.GetBytes(value);
                Array.Copy(flipBytes, 0, destArray, startIndex, 4);
            }
        }

       
        /// <summary>
        /// Reads the entire index file in order to get a breakdown of how shapes are broken up.
        /// </summary>
        /// <param name="filename">A string filename of the .shx file to read.</param>
        /// <returns>A List of ShapeHeaders that give offsets and lengths so that reading can be optimized</returns>
        public List<ShapeHeader> ReadIndexFile(string filename)
        {
            string shxFilename = filename;
            string ext = System.IO.Path.GetExtension(filename);
            
            if (ext != ".shx")
            {
                shxFilename = System.IO.Path.ChangeExtension(filename, ".shx");
            }
            if (shxFilename == null)
            {
                throw new NullReferenceException(MessageStrings.ArgumentNull_S.Replace("%S",filename));
            }

            if (System.IO.File.Exists(shxFilename) == false)
            {
                throw new System.IO.FileNotFoundException(MessageStrings.FileNotFound_S.Replace("%S",filename));
            }
            
            // This will store the header elements that we read from the file.
            List<ShapeHeader> result = new List<ShapeHeader>();


            // Use a the length of the file to dimension the byte array
            IO.BufferedBinaryReader bbReader = new IO.BufferedBinaryReader(shxFilename);

            if (bbReader.FileLength == 100)
            {
                // the file is empty, so we are done
                bbReader.Close();
                return result;
            }

            // Skip the header and begin reading from the first record
            bbReader.Seek(100, System.IO.SeekOrigin.Begin);

            _header.ShxLength = (int)bbReader.FileLength / 2;
            long length = bbReader.FileLength - 100;
           
            long numRecords = length / 8; // Each record consists of 2 Big-endian integers for a total of 8 bytes.
            for (long I = 0; I < numRecords; I++)
            {
                ShapeHeader sh = new ShapeHeader();
                sh.Offset = bbReader.ReadInt32(false);
                sh.ContentLength = bbReader.ReadInt32(false);
                result.Add(sh);
            }
            bbReader.Close();
            return result;
        }

        /// <summary>
        /// Ensures that the attribute table will have information that matches the current table of attribute information
        /// </summary>
        public void UpdateAttributes()
        {
            if (Attributes != null && Attributes.Table != null && Attributes.Table.Columns.Count > 0)
            {
                // The attributes have been loaded and will now replace the ones in the file.
            }
            else
            {
                // Only add an FID field if there are no attributes at all.
                DataTable newTable = new DataTable();
                newTable.Columns.Add("FID");
                for (int i = 0; i < Features.Count; i++)
                {
                    DataRow dr = newTable.NewRow();
                    dr["FID"] = i;
                    newTable.Rows.Add(dr);
                }
                if (Attributes != null) Attributes.Table = newTable;
            }

            //System.Data.DataRow drtemp = Attributes.Table.Rows[0];

            if (Attributes != null) Attributes.SaveAs(System.IO.Path.ChangeExtension(Filename, "dbf"), true);
        }

        /// <summary>
        /// This uses the filename of this shapefile to read the prj file of the same name
        /// and stores the result in the Projection class.
        /// </summary>
        public void ReadProjection()
        {
            Projection = new ProjectionInfo();
            string prjFile = System.IO.Path.ChangeExtension(Filename, ".prj");
            if(System.IO.File.Exists(prjFile))
            {
                Projection.Open(prjFile);
            }
        }

        /// <summary>
        /// Automatically uses the filename of this shapefile to save the projection
        /// </summary>
        public void SaveProjection()
        {
            string prjFile = System.IO.Path.ChangeExtension(Filename, ".prj");
            if (System.IO.File.Exists(prjFile))
            {
                System.IO.File.Delete(prjFile);
            }
            Projection.SaveAs(prjFile);            
        }

    }
}
