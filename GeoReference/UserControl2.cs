using System;
using System.Drawing;
using System.Windows.Forms;
using MapWinGIS;
using MW5.Api.Interfaces;

namespace GeoReference
{
    public partial class UserControl2 : UserControl
    {
            string workingFilename = "";
            int YHeight;

            public UserControl2()
            {
                InitializeComponent();
                
            }

            private bool IsNumeric(string val) => int.TryParse(val, out int result);
            private void MapControl1_MouseDown(object sender, MouseEventArgs e)
            {
                if (string.IsNullOrEmpty(workingFilename))
                {
                    MessageBox.Show("Please add an image to the map first.");
                    return;
                }

                double x = 0;
                double y = 0;
                mapControl1.PixelToProj(e.X, e.Y, out x, out y);
                x = Math.Abs(x);
                y = Math.Abs(y);

                //The returned coordinate is not actually a "projected" coordinate but is rather
                //a pixel location. The e.x and e.y is a MOUSE location on the "squished" image in the
                //view - to get the actual pixel from the image, run it through pixeltoproj. Since
                //it's not georeferenced already, the current reference system is pixels, not a projected
                //system.

                if (string.IsNullOrEmpty(pt1X.Text))
                {
                    pt1X.Text = x.ToString();
                    pt1Y.Text = y.ToString();
                    pt1Long.Focus();
                }
                else if (string.IsNullOrEmpty(pt2X.Text))
                {
                    pt2X.Text = x.ToString();
                    pt2Y.Text = y.ToString();
                    pt2Long.Focus();

                }
                else if (string.IsNullOrEmpty(pt3X.Text))
                {

                    pt3X.Text = x.ToString();
                    pt3Y.Text = y.ToString();
                    pt3Long.Focus();
                }
                else
                {

                    if (MessageBox.Show("You already have three points selected. Do you wish to clear the selected points and start fresh? Answer no to abort this click.", "Already Have 3 Points", MessageBoxButtons.YesNo, MessageBoxIcon.Information) == DialogResult.Yes)
                    {
                        pt1X.Text = "";
                        pt1Y.Text = "";
                        pt2X.Text = "";
                        pt2Y.Text = "";
                        pt3X.Text = "";
                        pt3Y.Text = "";
                        pt1Lat.Text = "";
                        pt1Long.Text = "";
                        pt2Lat.Text = "";
                        pt2Long.Text = "";
                        pt3Lat.Text = "";
                        pt3Long.Text = "";
                        //Use their point
                        pt1X.Text = x.ToString();
                        pt1Y.Text = y.ToString();
                        pt1Lat.Focus();
                    }
                }
            }

        private void Button2_Click(object sender, EventArgs e)
        {
            OpenFile();
        }

        private void OpenFile()
        {
            mapControl1.Layers.Clear();

            MapWinGIS.Image img = new MapWinGIS.Image();

            OpenFileDialog of = new OpenFileDialog();
            of.Multiselect = false;
            try
            {
                of.Filter = img.CdlgFilter;
            }
            catch (Exception ex)
            {
                of.Filter = "Image Files (*.*)|*.*";
            };

            of.Title = "Select Image...";
            string worldFilename = "";

            if (of.ShowDialog() == DialogResult.OK && of.FileName == "")
            {
                worldFilename = of.FileName.Substring(0, of.FileName.Length - 2);
                worldFilename += of.FileName.Substring(of.FileName.Length - 1);
                worldFilename += "w";
            }

            if (System.IO.File.Exists(worldFilename))
                if (MessageBox.Show("Warning - A world file already exists for this image! Do you wish to delete the world file and proceed to georeference the image?", "World File Exists", MessageBoxButtons.YesNo, MessageBoxIcon.Information) == DialogResult.Yes)
                    System.IO.File.Delete(worldFilename);
                else
                    return;

            img.Open(of.FileName, ImageType.USE_FILE_EXTENSION, false);
            YHeight = img.Height;
            mapControl1.ZoomToLayer(mapControl1.Layers.Add((ILayerSource)img, true));
            workingFilename = of.FileName;
            rdPan.Enabled = true;
            rdZoomIn.Enabled = true;
            rdZoomOut.Enabled = true;
            rdSelectPt.Enabled = true;
            rdSelectPt.Checked = true;
            //   mapControl1.MapCursor = (MW5.Api.Enums.MapCursor)MapWinGIS.tkCursor.crsrArrow;
            mapControl1.MapCursor = (MW5.Api.Enums.MapCursor)MapWinGIS.tkCursorMode.cmNone;
            //  mapControl1.SendMouseDown = true;
        }

        private void Button1_Click(object sender, EventArgs e)
            {
                pt1X.Text = "";
                pt1Y.Text = "";
                pt2X.Text = "";
                pt2Y.Text = "";
                pt3X.Text = "";
                pt3Y.Text = "";
                pt1Lat.Text = "";
                pt1Long.Text = "";
                pt2Lat.Text = "";
                pt2Long.Text = "";
                pt3Lat.Text = "";
                pt3Long.Text = "";

            }

        private void Button4_Click(object sender, EventArgs e)
        {
            this.ParentForm.Close();
        }

        private void Button3_Click(object sender, EventArgs e)
        {
            if (string.IsNullOrEmpty(workingFilename))
            {
                MessageBox.Show("Please add an image to the map first.");
                return;
            }

            if (string.IsNullOrEmpty(pt1X.Text.ToString()) || string.IsNullOrEmpty(pt1Y.Text.ToString()) || string.IsNullOrEmpty(pt2X.Text.ToString()) || string.IsNullOrEmpty(pt2Y.Text.ToString()) || string.IsNullOrEmpty(pt3X.Text.ToString()) || string.IsNullOrEmpty(pt3Y.Text.ToString()))
            {

                MessageBox.Show("You must have three points identified on the image in order to georeference the image. Please add a total of three points.", "Insufficient Points", MessageBoxButtons.OK, MessageBoxIcon.Exclamation);
                return;
            }

            if (string.IsNullOrEmpty(pt1Lat.Text.ToString()) || string.IsNullOrEmpty(pt1Long.Text.ToString()) || string.IsNullOrEmpty(pt2Lat.Text.ToString()) || string.IsNullOrEmpty(pt2Long.Text.ToString()) || string.IsNullOrEmpty(pt3Lat.Text.ToString()) || (string.IsNullOrEmpty(pt3Long.Text.ToString()) || IsNumeric(pt1Lat.Text.ToString()) || IsNumeric(pt1Long.Text.ToString()) || !IsNumeric(pt2Lat.Text.ToString()) || !IsNumeric(pt2Long.Text.ToString()) || !IsNumeric(pt3Lat.Text.ToString()) || !IsNumeric(pt3Long.Text.ToString())))
            {
                MessageBox.Show("Please enter the known coordinates (projected or lat/long) of the three points selected on the map.", "Specify Locations", MessageBoxButtons.OK, MessageBoxIcon.Exclamation);
                return;
            }

            double[] Coeffs = new double[5];
            Coeffs = Georeference(Convert.ToDouble(pt1X.Text.ToString()), Convert.ToDouble(pt2X.Text.ToString()), Convert.ToDouble(pt3X.Text.ToString()), Convert.ToDouble(pt1Y.Text.ToString()), Convert.ToDouble(pt2Y.Text.ToString()), Convert.ToDouble(pt3Y.Text.ToString()), Convert.ToDouble(pt1Lat.Text.ToString()), Convert.ToDouble(pt2Lat.Text.ToString()), Convert.ToDouble(pt3Lat.Text.ToString()), Convert.ToDouble(pt1Long.Text.ToString()), Convert.ToDouble(pt2Long.Text.ToString()), Convert.ToDouble(pt3Long.Text.ToString()));
            double[] RectifiedCoeffs = new double[5];

            if ((Coeffs[1] != 0 || Coeffs[2] != 0) & chbAutoRectify.Checked)
                RectifiedCoeffs = RectifyNonzeroRotation(ref workingFilename, Coeffs);

            if (RectifiedCoeffs == null)
            {
                CreateWorldFile(System.IO.Path.GetFileNameWithoutExtension(workingFilename) + "_Rectified" + System.IO.Path.GetExtension(workingFilename), RectifiedCoeffs);
                MessageBox.Show("The image has been georeferenced and rectified, and the world file has been written.", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
            }
            else if (Coeffs != null)
            {
                CreateWorldFile(workingFilename, Coeffs);
                MessageBox.Show("The image has been georeferenced. Rectification was not necessary or not selected. The world file has been written.", "Success", MessageBoxButtons.OK, MessageBoxIcon.Information);
            }


        }

        private void MapControl1_FileDropped(object sender, MW5.Api.Events.FileDroppedEventArgs e)
        {
            MapWinGIS.Grid g = new MapWinGIS.Grid();
            MapWinGIS.Image i = new MapWinGIS.Image();
            MapWinGIS.Shapefile sf = new MapWinGIS.Shapefile();

            if (e.Filename.ToLower().EndsWith(".shp"))
            {
                if (sf.Open(e.Filename))
                {
                    mapControl1.Layers.Add((ILayerSource)sf, true);
                }
            }
            else if (g.CdlgFilter.ToLower().IndexOf(System.IO.Path.GetExtension(e.Filename)) != -1)
            {

                if (g.Open(e.Filename))
                    mapControl1.Layers.Add((ILayerSource)g, true);
            }
            else if (i.CdlgFilter.ToLower().IndexOf(System.IO.Path.GetExtension(e.Filename)) != -1)
            {

                if (i.Open(e.Filename))
                    mapControl1.Layers.Add((ILayerSource)i, true);
            }
        }

        private void RdZoomIn_CheckedChanged(object sender, EventArgs e)
        {
            if (rdZoomIn.Checked)
            {
            //    mapControl1.MapCursor = (MW5.Api.Enums.MapCursor)MapWinGIS.tkCursor.crsrCross;
                mapControl1.MapCursor = MW5.Api.Enums.MapCursor.ZoomIn;
            //           mapControl1.SendMouseDown = false;

        }
    }

        private void RdZoomOut_CheckedChanged(object sender, EventArgs e)
        {
            if (rdZoomOut.Checked)
            {
                //   mapControl1.MapCursor = (MW5.Api.Enums.MapCursor)MapWinGIS.tkCursor.crsrCross;
                mapControl1.MapCursor = MW5.Api.Enums.MapCursor.ZoomOut;
            //           mapControl1.SendMouseDown = false;

        }
    }

        private void RdPan_CheckedChanged(object sender, EventArgs e)
        {
            if (rdPan.Checked)
            {
                //  mapControl1.MapCursor = (MW5.Api.Enums.MapCursor)MapWinGIS.tkCursor.crsrCross;
                mapControl1.MapCursor = MW5.Api.Enums.MapCursor.Pan;
            //           mapControl1.SendMouseDown = false;
        }
    }

        private void RdSelectPt_CheckedChanged(object sender, EventArgs e)
        {
            if (rdSelectPt.Checked)
            {

                mapControl1.MapCursor = MW5.Api.Enums.MapCursor.Selection;
                //   mapControl1.MapCursor = MW5.Api.Enums.MapCursor.None;
            // mapControl1..MouseDown = false;
            }
        }
        private double[] Georeference(double Point1_Img_X, double Point2_Img_X, double Point3_Img_X, double Point1_Img_Y, double Point2_Img_Y, double Point3_Img_Y, double Point1_Lat, double Point2_Lat, double Point3_Lat, double Point1_Long, double Point2_Long, double Point3_Long)
        {
            //This function creates the text for the world file based on the three points
            //Derived from the Affine Transform and using a little algebra
            //The result should be 6 coefficients
            //A
            //B
            //C
            //D
            //E
            //F
            //Longitude = A * X + C * Y + E
            //Latitude = B * X + D * Y + F
            //So with 3 points, we have 6 equations and 6 unknowns
            //Separate the latitude and longitude equations, and you have two systems with 3 equations and 3 unknowns

            double dA, dB, dC, dD, dE, dF;
            double ln1, ln2, ln3, X1, X2, X3;
            double lat1, lat2, lat3, Y1, Y2, Y3;
            double gamma;

            // You could obtain these values using any method, but my values are in textboxes
            ln1 = Point1_Long;
            ln2 = Point2_Long;
            ln3 = Point3_Long;
            X1 = Point1_Img_X;
            X2 = Point2_Img_X;
            X3 = Point3_Img_X;
            lat1 = Point1_Lat;
            lat2 = Point2_Lat;
            lat3 = Point3_Lat;
            Y1 = Point1_Img_Y;
            Y2 = Point2_Img_Y;
            Y3 = Point3_Img_Y;

            //Prevent possible division by 0

            if ((Y2 - Y3) == 0)
                gamma = 0;
            else
                gamma = (Y1 - Y3) / (Y2 - Y3);


            //Longitude based Coefficients

            dA = (ln1 - ln3 - gamma * (ln2 - ln3)) / (X1 - X3 + gamma * (X3 - X2));

            if (Y2 - Y3 == 0) //Prevent division by 0
                dC = ln2 - ln3;
            else
                dC = (ln2 - ln3 + dA * (X3 - X2)) / (Y2 - Y3);


            dE = ln3 - dA * X3 - dC * Y3;

            //Latitude based Coefficients

            dB = (lat1 - lat3 - gamma * (lat2 - lat3)) / (X1 - X3 + gamma * (X3 - X2));

            if (Y2 - Y3 == 0)  //Prevent division by 0
                dD = 0;
            else
                dD = (lat2 - lat3 + dB * (X3 - X2)) / (Y2 - Y3);


            dF = lat3 - dB * X3 - dD * Y3;

            double[] retVal = new double[5];

            retVal[0] = dA;
            retVal[1] = dB;
            retVal[2] = dC;
            retVal[3] = -dD;
            retVal[4] = dE;
            retVal[5] = dF + (dD * Convert.ToDouble(YHeight));

            return retVal;
        }

        private double[] RectifyNonzeroRotation(ref string imgFilename, double[] Coeffs)
        {
            try
            {
                System.Drawing.Bitmap img = new System.Drawing.Bitmap(imgFilename);

                if (img == null)
                {
                    MessageBox.Show("Unable to rectify the image so that north is up. This could be because it's an advanced image format, e.g. ECW or SID. Georeferencing with rotation or skew will be possible however.", "Unable to Rectify", MessageBoxButtons.OK, MessageBoxIcon.Exclamation);
                    return null;
                }

                if (Coeffs.Length != 6)
                {
                    MessageBox.Show("Too few or too many coefficients. Should have 5.");
                    return null;
                }

                return RectifyNonzeroRotation(img, imgFilename, Coeffs[0], Coeffs[1], Coeffs[2], Coeffs[3], Coeffs[4], Coeffs[5]);
            }
            catch (Exception ex)
            {
                System.Diagnostics.Debug.WriteLine(ex.ToString());
                MessageBox.Show("Unable to rectify the image so that north is up. This could be because it's an advanced image format, e.g. ECW or SID. Georeferencing with rotation or skew will be possible however.", "Unable to Rectify", MessageBoxButtons.OK, MessageBoxIcon.Exclamation);
                return null;
            }
        }

        private double[] RectifyNonzeroRotation(System.Drawing.Bitmap Source, string outputFilename, double dA, double dB, double dC, double dD, double dE, double dF)
        {
            //dA, dB, dC, dD, dE, dF  -- Hold the previously calculated Affine 
            //Source -- an already loaded but unrectified bitmap
            int dX = 0, dY = 0, extraX = 0, extraY;
            Bitmap Output;
            Graphics G;
            System.Drawing.Drawing2D.Matrix M;
        //      System.IO.StreamWriter sw;

            if (dA == 0.0 || dD == 0.0 || dE == 0.0 || dF == 0.0)
            {
                MessageBox.Show("Please obtain the Affine Coefficients for this picture first.");
                return null;
            }

            //We will create a large enough bitmap to hold the entire rotated image
            extraX = (int)Math.Abs(dC / dA * Convert.ToDouble(Source.Height));
            extraY = (int)Math.Abs(dB / dD * Convert.ToDouble(Source.Width));
            Output = new Bitmap(Source.Width + extraX, Source.Height + extraY);
            G = Graphics.FromImage(Output);

            //If the coefficients are in alphabetical order in the world file:
            //
            //A
            //B
            //C
            //D
            //E
            //F
            //
            //X1 = Ax + Cy + E
            //Y1 = Bx + Dy + F
            //
            //As an example, if you wanted to literally draw the projected image
            //using the affine coordinates, you would use the following Matrix:
            //
            //| A     B     0 |   
            //|               |       
            //| C     D     0 |    
            //|               |      
            //| E     F     1 |    
            //
            //But to correct the image, we just need to rotate and skew,
            //specified by B and C.  However, since our B and C terms are in
            //world coordinates, we need to use A and D in order to calculate 
            //the skew/rotation in pixel coordinates
            //
            //|   1        B/D          0      |
            //|                                |
            //|   C/A       1           0      |
            //|                                |
            //|   dX       dY           1      |
            //
            //
            //Sometimes the corrected image will have some blank space at the top
            //left corner, so we need to account for that in our output image by
            //shifting the target location for the top left corner if necessary.

            //If the bottom is further left than the top left corner, shift the image right
            if (dC < 0 & dA > 0)
                dX = extraX;
            if (dC > 0 & dA < 0)
                dX = -extraX;

            //If the right edge is higher up than the top left corner, shift the image down
            if (dB > 0 & dD < 0)
                dY = -extraY;
            if (dB < 0 & dD > 0)
                dY = extraY;

            //Create the transform matrix
            M = new System.Drawing.Drawing2D.Matrix((float)1, (float)(dB / dD), (float)(dC / dA), 1, (float)dX, (float)dY);
            G.Transform = M;

            //Draw the transformed of our existing image "Source"
            G.DrawImage(Source, 0, 0, Source.Width + extraX, Source.Height + extraY);

            //Save the rectified image to the original filename with "prj" added to it
            string filename = System.IO.Path.GetFileNameWithoutExtension(outputFilename) + "_Rectified" + System.IO.Path.GetExtension(outputFilename);
            //.NET isn't smart enough to detect filetype from extension:
            if (filename.ToLower().EndsWith(".bmp"))
                Output.Save(filename, System.Drawing.Imaging.ImageFormat.Bmp);
            else if (filename.ToLower().EndsWith(".jpg"))
                Output.Save(filename, System.Drawing.Imaging.ImageFormat.Jpeg);
            else if (filename.ToLower().EndsWith(".gif"))
                Output.Save(filename, System.Drawing.Imaging.ImageFormat.Gif);
            else if (filename.ToLower().EndsWith(".png"))
                Output.Save(filename, System.Drawing.Imaging.ImageFormat.Png);
            else if (filename.ToLower().EndsWith(".tif") || filename.ToLower().EndsWith(".tiff"))
                Output.Save(filename, System.Drawing.Imaging.ImageFormat.Tiff);
            else if (filename.ToLower().EndsWith(".emf"))
                Output.Save(filename, System.Drawing.Imaging.ImageFormat.Emf);
            else if (filename.ToLower().EndsWith(".exif"))
                Output.Save(filename, System.Drawing.Imaging.ImageFormat.Exif);
            else if (filename.ToLower().EndsWith(".wmf"))
                Output.Save(filename, System.Drawing.Imaging.ImageFormat.Wmf);
            else
                //Take our chances
                Output.Save(filename);

            //New rectified coordinates
            dB = 0.0;
            dC = 0.0;
            dE = dE - dX * dA;
            dF = dF - dY * dD;

            //Textbox showing coordinates
            double[] retVal = new double[5];

            retVal[0] = dA;
            retVal[1] = dB;
            retVal[2] = dC;
            retVal[3] = dD;
            retVal[4] = dE;
            retVal[5] = dF;

            return retVal;
        }

        private void CreateWorldFile(string imageFilename, double[] Coeffs)
        {
            //Create the world file for the rectified image
            //Do this using as the extention the first letter of the original image filename,
            //then the last letter of the image, then the letter "w".
            //i.e., for .JPG, the world file will be .JGW
            //for .BMP, it will be .BPW

            string outputFilename = imageFilename.Substring(0, imageFilename.Length - 2);
            outputFilename += imageFilename.Substring(imageFilename.Length - 1);
            outputFilename += "w";

            System.IO.StreamWriter sw = System.IO.File.CreateText(outputFilename);
            sw.WriteLine(Coeffs[0].ToString());
            sw.WriteLine(Coeffs[1].ToString());
            sw.WriteLine(Coeffs[2].ToString());
            sw.WriteLine(Coeffs[3].ToString());
            sw.WriteLine(Coeffs[4].ToString());
            sw.WriteLine(Coeffs[5].ToString());
            sw.Close();
        }

        private void LinkLabel1_LinkClicked(object sender, LinkLabelLinkClickedEventArgs e)
        {
            MessageBox.Show("You can use this tool to georeference any image that MapWindow supports, including advanced formats like ECW and Mr. Sid." +
            Environment.NewLine + Environment.NewLine + "However, you can only *rectify* images supported by the .NET framework, such as .JPG, .BMP, .GIF, etc."
            + Environment.NewLine + Environment.NewLine + "Therefore, if you are using this tool to georeference advanced image formats please uncheck this box.", "Warning", MessageBoxButtons.OK, MessageBoxIcon.Information);

        }

        public void BtnOk_Click(object sender, EventArgs e)
        {
            ;
        }

        public void BtnCancel_Click(object sender, EventArgs e)
        {
            ;
        }

        private void aboutToolStripMenuItem_Click(object sender, EventArgs e)
        {
            AboutBox1 aboutBox1 = new AboutBox1();
            aboutBox1.Show();

        }

        private void openToolStripMenuItem_Click(object sender, EventArgs e)
        {
            OpenFile();
        }

        private void exitToolStripMenuItem_Click(object sender, EventArgs e)
        {
            ParentForm.Close();
        }
    }
}
