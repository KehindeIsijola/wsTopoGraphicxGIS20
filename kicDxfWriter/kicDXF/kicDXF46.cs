using System;
using System.Collections.Generic;
using System.Collections;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.IO;
using System.Drawing;
using System.Windows.Forms;


namespace kicDXF
{

   public class MkicDXF
    {
        ArrayList mLayers = new ArrayList();
        public string dxfTxtFont;

        public MkicDXF()
        { }
        public void DxfBegin(string myDXFFile, int AcadVersion)
        {
            string strVersion = GetVersionName(AcadVersion);
            if(File.Exists(myDXFFile))
            {
                String Txt = "Press Yes to Overwrite(Old contents will be deleted!)";
                if (MessageBox.Show(Txt, myDXFFile + "Exists!", MessageBoxButtons.YesNo, MessageBoxIcon.Information) == DialogResult.No)
                    return;
                File.Delete(myDXFFile);
            }

            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(999);
                To_Dxf.WriteLine("AutoCad Plot of TopoGraphicxGIS Output");
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("SECTION");
                To_Dxf.WriteLine(2);
                To_Dxf.WriteLine("HEADER");
                //To_Dxf.WriteLine(9);
                //To_Dxf.WriteLine("$ACADVER");
                //To_Dxf.WriteLine(1);
                //To_Dxf.WriteLine(strVersion);
                To_Dxf.WriteLine(9);
                To_Dxf.WriteLine("$ANGBASE");
                To_Dxf.WriteLine(50);
                To_Dxf.WriteLine(90.0);
                To_Dxf.WriteLine(9);
                To_Dxf.WriteLine("$ANGDIR");
                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(1);
                To_Dxf.WriteLine(9);
                To_Dxf.WriteLine("$AUNITS");
                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(1);
                To_Dxf.WriteLine(9);
                To_Dxf.WriteLine("$PDMODE");
                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(64);
                To_Dxf.WriteLine(9);
                To_Dxf.WriteLine("$PDSIZE");
                To_Dxf.WriteLine(5.0);
                To_Dxf.WriteLine(9);
               // To_Dxf.WriteLine("$DIMSE1");// suppress dim line1
               // To_Dxf.WriteLine(70);
               // To_Dxf.WriteLine(0);
               // To_Dxf.WriteLine(9);
               // To_Dxf.WriteLine("$DIMSE2");// suppress dim line 2
               // To_Dxf.WriteLine(70);
               // To_Dxf.WriteLine(0);
               // To_Dxf.WriteLine(9);
                To_Dxf.WriteLine("$AUPREC");
                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(6);
                To_Dxf.WriteLine(9);
              //  To_Dxf.WriteLine("$DIMSD1");
              //  To_Dxf.WriteLine(70);
              //  To_Dxf.WriteLine(0);
              //  To_Dxf.WriteLine(9);
              //  To_Dxf.WriteLine("$DIMSD2");
              //  To_Dxf.WriteLine(70);
              //  To_Dxf.WriteLine(0);
              //  To_Dxf.WriteLine(9);
                To_Dxf.WriteLine("$DIMAUNIT");
                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(1);
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("ENDSEC");
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("SECTION");
                To_Dxf.WriteLine(2);
                To_Dxf.WriteLine("ENTITIES");
            }
        }
        public void DxfEnd(string myDXFFile, int nVersion)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {

                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("ENDSEC");
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("EOF");
            }
            String Txt = "AutoCad Version " + GetVersionName(nVersion) + Environment.NewLine + "File saved as " + myDXFFile;
            MessageBox.Show(Txt);

        }
        public void DrawPoint(float x, float y, string myDXFFile, int iColor, string layer)
        {

            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                // Creation of an output stream objet in text mode.
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("POINT");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(10);   // XYZ 
                To_Dxf.WriteLine(x);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(0.0);
                To_Dxf.WriteLine(0);

            }
        }
        public void DrawPoint3D(double x, double y, double z, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                // Creation of an output stream objet in text mode.
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("POINT");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(10);   // XYZ 
                To_Dxf.WriteLine(x);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(z);
                To_Dxf.WriteLine(0);
            }
        }
        public void DrawLine(float x1, float y1, float x2, float y2, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                // Creation of an output stream objet in text mode.
                // Draw the line
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("LINE");
                //	To_Dxf.WriteLine( 5	);
                //	To_Dxf.WriteLine(330);
                //	To_Dxf.WriteLine("1F");
                //	To_Dxf.WriteLine(100);
                //	To_Dxf.WriteLine("AcDbEntity");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                //	To_Dxf  << 100);
                //	To_Dxf  << "AcDbLine");
                To_Dxf.WriteLine(10);
                To_Dxf.WriteLine(x1);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y1);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(0.0);
                To_Dxf.WriteLine(11);
                To_Dxf.WriteLine(x2);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(21);
                To_Dxf.WriteLine(y2);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(31);
                To_Dxf.WriteLine(0.0);
                To_Dxf.WriteLine(0);
            }
        }
        public void DrawLine3D(float x1, float y1, float z1, float x2, float y2, float z2, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                // Creation of an output stream objet in text mode.
                // Draw the line
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("LINE");
                //	To_Dxf.WriteLine( 5	);
                //	To_Dxf.WriteLine(330);
                //	To_Dxf.WriteLine("1F");
                //	To_Dxf.WriteLine(100);
                //	To_Dxf.WriteLine("AcDbEntity");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                //	To_Dxf  << 100);
                //	To_Dxf  << "AcDbLine");
                To_Dxf.WriteLine(10);
                To_Dxf.WriteLine(x1);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y1);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(z1);
                To_Dxf.WriteLine(11);
                To_Dxf.WriteLine(x2);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(21);
                To_Dxf.WriteLine(y2);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(31);
                To_Dxf.WriteLine(z2);
                To_Dxf.WriteLine(0);
            }
        }
        public void DrawCircle(float radius, float x, float y, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {

                // Draw the circle
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("CIRCLE");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(10);   // XYZ is the Center point of circle
                To_Dxf.WriteLine(x);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(0.0);
                // Z in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(40);
                To_Dxf.WriteLine(radius);
                // radius of circle
                To_Dxf.WriteLine(0);
            }
        }
        public void DrawText(float x, float y, float th, float rot, string text, string myDXFFile, int iColor, string layer)
        {

            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                // Draw the text
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("TEXT");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(10);
                To_Dxf.WriteLine(x);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(0.0);
                To_Dxf.WriteLine(40);
                To_Dxf.WriteLine(th);
                // text heigth
                To_Dxf.WriteLine(1);
                To_Dxf.WriteLine(text);
                // the string to write
                To_Dxf.WriteLine(50);
                To_Dxf.WriteLine(rot);
                To_Dxf.WriteLine(0);
                // text rotation in decimal degrees
            }
        }
        public void DrawEllipse(float ratio, PointF centre, PointF major, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {

                // Draw the circle
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("ELLIPSE");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(10);   // XYZ is the Center point of circle
                To_Dxf.WriteLine(centre.X);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(centre.Y);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(0.0);
                To_Dxf.WriteLine(11);   // XYZ is the Center point of circle
                To_Dxf.WriteLine(major.X);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(21);
                To_Dxf.WriteLine(major.Y);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(31);
                To_Dxf.WriteLine(0.0);

                To_Dxf.WriteLine(40);
                To_Dxf.WriteLine(ratio);
                // radius of circle
                To_Dxf.WriteLine(0);
            }

        }
        /// <param name="layer"></param>
        public void DrawSpline(ref List<PointF> vertexes, double th, double rot, string txtString, string myDXFFile, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {

                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("SPLINE");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);

                To_Dxf.WriteLine(44);
                To_Dxf.WriteLine(0.000000001);
                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(2);
                To_Dxf.WriteLine(71);
                To_Dxf.WriteLine(2);
                foreach (PointF point in vertexes)
                {
                    To_Dxf.WriteLine(11);   // XYZ 
                    To_Dxf.WriteLine(point.X);
                    // X in UCS (User Coordinate System)coordinates
                    To_Dxf.WriteLine(21);
                    To_Dxf.WriteLine(point.Y);
                    // Y in UCS (User Coordinate System)coordinates
                    To_Dxf.WriteLine(30);
                    To_Dxf.WriteLine(0.0);

                }
                To_Dxf.WriteLine(0);
                    }
        }

        public void DrawMText(float x, float y, float th, float rot, ArrayList textArray, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                // Draw the text
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("MTEXT");
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("AcDbEntity");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("AcDbMText");
                To_Dxf.WriteLine(10);
                To_Dxf.WriteLine(x);
                // X in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y);
                // Y in UCS (User Coordinate System)coordinates
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(0.0);
                // text heigth
                To_Dxf.WriteLine(40);
                To_Dxf.WriteLine(th);
                // reference rectangle width
                To_Dxf.WriteLine(41);
                int tw = GetTextWidth(th, textArray, dxfTxtFont);
                To_Dxf.WriteLine(Convert.ToSingle(tw));
                // attachment point
                To_Dxf.WriteLine(71);
                To_Dxf.WriteLine(1);// top left
                string str = "";

                foreach (string s in textArray)
                {
                    // the string to write
                    while (str.Length <= 250)
                        str += s+"\\P";
                    if(str.Length <= 250)
                    {
                      To_Dxf.WriteLine(3);
                      To_Dxf.WriteLine(str);
                      str = ""; 
                    }
                    else
                    {
                        To_Dxf.WriteLine(1);
                        To_Dxf.WriteLine(str);
                        str = "";

                    }

                }

                To_Dxf.WriteLine(50);
                To_Dxf.WriteLine(rot);
                To_Dxf.WriteLine(0);
            }
            // text rotation in decimal degrees

        }
        public void DrawTaggedPolyLine(ref List<PointF> points, float th, string tag, string myDXFFile, int iColor, string layer)
        {
            DrawPolyLine(ref points, th, myDXFFile, iColor, layer);
            DrawText(points[0].X, points[0].Y, th, 0.0f, tag, myDXFFile, iColor, layer);

        }
        public void DrawPolyLine(ref List<PointF> points, float th, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);// <<< POLYLINE entity
                To_Dxf.WriteLine("AcDbEntity");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("AcDb2dPolyLine");
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(90);
                To_Dxf.WriteLine(points.Count<PointF>());
                To_Dxf.WriteLine(70);// 
                To_Dxf.WriteLine(1);
                To_Dxf.WriteLine(43);
                To_Dxf.WriteLine(0.0);
                foreach (PointF point in points)
                {
                    To_Dxf.WriteLine(10);// <<< x - coord group code
                    To_Dxf.WriteLine(point.X);// - coord value
                    To_Dxf.WriteLine(20);// <<< y - coord group code
                    To_Dxf.WriteLine(point.Y);// - coord value
                }
                To_Dxf.WriteLine(0);

            }
        }
        public void DrawPolyLine3D(ref List<PointF> points, List<float> z, float th, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);// <<< POLYLINE entity
                To_Dxf.WriteLine("AcDbEntity");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("AcDb3dPolyLine");
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(90);
                To_Dxf.WriteLine(points.Count<PointF>());
                To_Dxf.WriteLine(70);// 
                To_Dxf.WriteLine(1);
                To_Dxf.WriteLine(43);
                To_Dxf.WriteLine(0.0);
                int i = 0;
                foreach (PointF point in points)
                {
                    To_Dxf.WriteLine(10);// <<< x - coord group code
                    To_Dxf.WriteLine(point.X);// - coord value
                    To_Dxf.WriteLine(20);// <<< y - coord group code
                    To_Dxf.WriteLine(point.Y);// - coord value
                    To_Dxf.WriteLine(30);
                    To_Dxf.WriteLine(z[i++]);
                }
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine(0);

            }
        }
        public void DrawPolyGon(ref List<PointF> points, float th, string text, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);// <<< POLYLINE entity
                To_Dxf.WriteLine("AcDbEntity");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("AcDb2dPolyGon");
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(90);
                To_Dxf.WriteLine(points.Count<PointF>());
                To_Dxf.WriteLine(70);// 
                To_Dxf.WriteLine(1);
                To_Dxf.WriteLine(43);
                To_Dxf.WriteLine(0.0);
                foreach (PointF point in points)
                {
                    To_Dxf.WriteLine(10);// <<< x - coord group code
                    To_Dxf.WriteLine(point.X);// - coord value
                    To_Dxf.WriteLine(20);// <<< y - coord group code
                    To_Dxf.WriteLine(point.Y);// - coord value
                }
                To_Dxf.WriteLine(0);

            }
        }
        public void DrawPolyGon(ref List<PointF> points, List<float> z, float th, float rot, string text, string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);// <<< POLYLINE entity
                To_Dxf.WriteLine("AcDbEntity");
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("AcDb3dPolyGon");
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(90);
                To_Dxf.WriteLine(points.Count<PointF>());
                To_Dxf.WriteLine(70);// 
                To_Dxf.WriteLine(1);
                To_Dxf.WriteLine(43);
                To_Dxf.WriteLine(0.0);
                int i = 0;
                foreach (PointF point in points)
                {
                    To_Dxf.WriteLine(10);// <<< x - coord group code
                    To_Dxf.WriteLine(point.X);// - coord value
                    To_Dxf.WriteLine(20);// <<< y - coord group code
                    To_Dxf.WriteLine(point.Y);// - coord value
                    To_Dxf.WriteLine(30);
                    To_Dxf.WriteLine(z[i++]);
                }
                To_Dxf.WriteLine(0);

            }
        }
        public void DrawDimensionbd(double x1, double y1, double x2, double y2, float th, double offset, float rot, string text, string myDXFFile, int iColor, string layer)
        {
            Dimension(x1, y1, x2, y2, rot, text, myDXFFile);

            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);// 
                To_Dxf.WriteLine("AcDbAlignedDimension");


                To_Dxf.WriteLine(13);
                To_Dxf.WriteLine(x1);
                To_Dxf.WriteLine(23);
                To_Dxf.WriteLine(y1);
                To_Dxf.WriteLine(33);
                To_Dxf.WriteLine(0.0);//z1

                To_Dxf.WriteLine(14);
                To_Dxf.WriteLine(x2);
                To_Dxf.WriteLine(24);
                To_Dxf.WriteLine(y2);
                To_Dxf.WriteLine(34);
                To_Dxf.WriteLine(0.0);//z2

                double x = (x1 + x2) / 2.0;
                double y = (y1 + y2) / 2.0;
                To_Dxf.WriteLine(10);
                To_Dxf.WriteLine(x);
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y);
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(0.0);//z

                To_Dxf.WriteLine(11);
                To_Dxf.WriteLine(x);
                To_Dxf.WriteLine(21);
                To_Dxf.WriteLine(y);
                To_Dxf.WriteLine(31);
                To_Dxf.WriteLine(0.0);// z

                To_Dxf.WriteLine(0);

            }
        }

        private void Dimension(double x1, double y1, double x2, double y2, float rot, string text, string myDXFFile, int DimType = 1)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("AcDbDimension");
                To_Dxf.WriteLine(280);
                To_Dxf.WriteLine(0); // vs2010
                To_Dxf.WriteLine(2);
                To_Dxf.WriteLine("*DI");// Aligned dimension


                double x = (x1 + x2) / 2.0;
                double y = (y1 + y2) / 2.0;
                To_Dxf.WriteLine(10);
                To_Dxf.WriteLine(x);
                To_Dxf.WriteLine(20);
                To_Dxf.WriteLine(y);
                To_Dxf.WriteLine(30);
                To_Dxf.WriteLine(0.0);//z

                To_Dxf.WriteLine(11);
                To_Dxf.WriteLine(x2);
                To_Dxf.WriteLine(21);
                To_Dxf.WriteLine(y2);
                To_Dxf.WriteLine(31);
                To_Dxf.WriteLine(0.0);//z


                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(DimType);//DimType = Aligned dimension
                To_Dxf.WriteLine(71);
                To_Dxf.WriteLine(5);// 
                To_Dxf.WriteLine(72);
                To_Dxf.WriteLine(2);// text line spaceing
                To_Dxf.WriteLine(41);
                To_Dxf.WriteLine(0.25);// 
                To_Dxf.WriteLine(42);
                To_Dxf.WriteLine(text);//
                To_Dxf.WriteLine(53);
                To_Dxf.WriteLine(0.0);// 
                To_Dxf.WriteLine(51);
                To_Dxf.WriteLine(rot);// rotation angle
                To_Dxf.WriteLine(3);
                To_Dxf.WriteLine("Standard");// 
                To_Dxf.WriteLine(0);

            }

        }
        private void CommonEntityCodes(string myDXFFile, int iColor, string layer)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine("AcDbDimension");
                To_Dxf.WriteLine(5);
                To_Dxf.WriteLine(182);
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine(330);
                To_Dxf.WriteLine(1F);
                To_Dxf.WriteLine(8);
                To_Dxf.WriteLine(layer);
                //   To_Dxf.WriteLine(6);// line type
                //   To_Dxf.WriteLine("BYLAYER");
                //   To_Dxf.WriteLine(62);// color
                //   To_Dxf.WriteLine("BYLAYER");
                To_Dxf.WriteLine(370);
                To_Dxf.WriteLine(1);// line weight
                                    //     To_Dxf.WriteLine(48);
                                    //     To_Dxf.WriteLine(1.0);// Attachment point
                To_Dxf.WriteLine(60);
                To_Dxf.WriteLine(0);// visibility
                To_Dxf.WriteLine(0);

            }
        }
        private void Layer(string myDXFFile, string layerName, int iColor, string lineType)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);// <<< POLYLINE entity
                To_Dxf.WriteLine("AcDbLayerTableRecord");
                To_Dxf.WriteLine(2);
                To_Dxf.WriteLine(layerName);
                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(iColor);
                To_Dxf.WriteLine(6);// line type
                To_Dxf.WriteLine(lineType);
                To_Dxf.WriteLine(290);
                To_Dxf.WriteLine(1);// plotting
                To_Dxf.WriteLine(370);
                To_Dxf.WriteLine(1);//line weight
                To_Dxf.WriteLine(0);
            }
        }
        private void LineType(string myDXFFile, string lineTypeName, int iColor, string lineType)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("AcDbLinetypeTableRecord");
                To_Dxf.WriteLine(2);
                To_Dxf.WriteLine(lineTypeName);
                To_Dxf.WriteLine(3);
                To_Dxf.WriteLine("Continuous");
                To_Dxf.WriteLine(72);
                To_Dxf.WriteLine(65);
                To_Dxf.WriteLine(73);
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine(62);
                To_Dxf.WriteLine(40);
                To_Dxf.WriteLine(0.0);
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine(0);
            }
        }

        private void TextStyle(string myDXFFile, string TextStyleName, string FontName)
        {
            using (StreamWriter To_Dxf = new StreamWriter(myDXFFile, true, Encoding.UTF8))
            {
                To_Dxf.WriteLine(100);
                To_Dxf.WriteLine("(AcDbTextStyleTableRecord");
                To_Dxf.WriteLine(2);
                To_Dxf.WriteLine(TextStyleName);
                To_Dxf.WriteLine(70);
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine(40);
                To_Dxf.WriteLine(0.0);
                To_Dxf.WriteLine(41);
                To_Dxf.WriteLine(1.0);
                To_Dxf.WriteLine(3);
                To_Dxf.WriteLine(FontName);
                To_Dxf.WriteLine(4);
                To_Dxf.WriteLine(" ");
                To_Dxf.WriteLine(1071);
                To_Dxf.WriteLine(34);
                To_Dxf.WriteLine(0);
                To_Dxf.WriteLine(0);
            }
        }
        private string GetVersionName(int aCadVersion)
        {
            switch (aCadVersion)
            {
                //
                // Summary:
                //     Unknown AutoCAD DXF file.
                case 0:
                    return "unknown";
                //
                // Summary:
                case 1:
                    return "Ac1006";// AutoCAD R10 DXF file.
                                    //
                case 2:             //     AutoCAD R11 and R12 DXF file.
                    return "AC1009";
                case 3:
                    return "AC1012"; //     AutoCAD R13 DXF file.
                case 4:
                    return "AC1014";// R14
                case 5:
                    return "AC1015";// = AutoCAD 2000;
                case 6:
                    return "AC1018";// = AutoCAD 2004;

                case 7:
                    return "AC1021";// = AutoCAD 2007;

                case 8:
                    return "AC1024";// = AutoCAD 2010
                case 9:
                    return "AC1027";// = AutoCAD 2013
                case 10:
                    return "AC1032";// = AutoCAD 2018
            }

            return "Unknown";
        }

        public void DrawSolid(double x1, double y1, double x2, double y2, string myDXFFile, string layer)
        {

        }


        /// <param name="layer"></param>
        /// <returns></returns>
        public int DXFGridLines(double x1, double y1, double x2, double y2, string du, double GridX, double GridY, string myDXFFile, string layer)
        {

            int iColor = 7;
            int nSpacesX = (int)((x2 - x1) / GridX + 0.5);
            int nSpacesY = (int)((y2 - y1) / GridY + 0.5);
            double y3 = y1 + GridY * nSpacesY;
            double x3 = x1 + GridX * nSpacesX;
            x3 = x3 > x2 ? x2 : x3;
            y3 = y3 > y2 ? y2 : y3;

            DrawLine(Convert.ToSingle(x1), Convert.ToSingle(y1), Convert.ToSingle(x1), Convert.ToSingle(y3), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x1), Convert.ToSingle(y3), Convert.ToSingle(x3), Convert.ToSingle(y3), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x3), Convert.ToSingle(y3), Convert.ToSingle(x3), Convert.ToSingle(y1), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x1), Convert.ToSingle(y1), Convert.ToSingle(x3), Convert.ToSingle(y1), myDXFFile, iColor, layer);
            double x31, y31;

            for (int i = 1; i <= nSpacesY; i++)
            {
                double nn = (double)i;
                y31 = Convert.ToSingle(y1) + (GridY * nn);
                y31 = y31 > y2 ? y2 : y31;
                DrawLine(Convert.ToSingle(x1), Convert.ToSingle(y31), Convert.ToSingle(x3), Convert.ToSingle(y31), myDXFFile, iColor, layer);
            }

            for (int i = 1; i <= nSpacesX; i++)
            {
                double nn = (double)i;
                x31 = x1 + (GridX * nn);
                x31 = x31 > x2 ? x2 : x31;
                DrawLine(Convert.ToSingle(x31), Convert.ToSingle(y1), Convert.ToSingle(x31), Convert.ToSingle(y3), myDXFFile, iColor, layer);
            }

            double size = 2.0;
            string Title5;
            for (int i = 0; i <= nSpacesY; i++)
            {
                double nn = (double)i;
                y31 = y1 + (GridY * nn);
                y31 = y31 > y2 ? y2 : y31;
                Title5 = string.Format("{0:F0}" + du + "N", y31);
                DrawText(Convert.ToSingle(x1) - 11.0f, Convert.ToSingle(y31), Convert.ToSingle(size), 0.0f, Title5, myDXFFile, iColor, layer);// right
                DrawText(Convert.ToSingle(x3), Convert.ToSingle(y31), Convert.ToSingle(size), 0.0f, Title5, myDXFFile, iColor, layer);// left
            }

            for (int i = 0; i <= nSpacesX; i++)
            {
                double nn = (double)i;
                x31 = x1 + (GridX * nn);
                x31 = x31 > x2 ? x2 : x31;
                Title5 = string.Format("{0:F0}" + du + "E", x31);
                DrawText(Convert.ToSingle(x31), Convert.ToSingle(y3) - 1.0f, Convert.ToSingle(size), -90.0f, Title5, myDXFFile, iColor, layer);// up
                DrawText(Convert.ToSingle(x31), Convert.ToSingle(y1) + 2.5f, Convert.ToSingle(size), 90.0f, Title5, myDXFFile, iColor, layer);// down
            }
            return 5;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="minX"></param>
        /// <param name="minY"></param>
        /// <param name="maxX"></param>
        /// <param name="maxY"></param>
        /// <param name="du"></param>

        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawPointGrid(double x, double y, double minX, double minY, double maxX, double maxY, string du, string myDXFFile, string layer)
        {
            int iColor = 7;
            DrawLine(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(minX), Convert.ToSingle(y), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(maxX), Convert.ToSingle(y), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(x), Convert.ToSingle(minY), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(x), Convert.ToSingle(maxY), myDXFFile, iColor, layer);

            double size = 2.0;
            string Title5;
            Title5 = string.Format("{0:F3}" + du + "N", y);
            DrawText(Convert.ToSingle(maxX) - 16.0f, Convert.ToSingle(y) + 0.5f, Convert.ToSingle(size), 0.0f, Title5, myDXFFile, iColor, layer);

            Title5 = string.Format("{0:F3}" + du + "E", x);
            DrawText(Convert.ToSingle(x) - 0.5f, Convert.ToSingle(minY) + 1.0f, Convert.ToSingle(size), 90.0f, Title5, myDXFFile, iColor, layer);
            return true;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="maxY"></param>
        /// <param name="th"></param>
        /// <param name="np"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawNorthPoint(double x, double y, double maxY, double th, string np, string myDXFFile, string layer)
        {
            int iColor = 7;
            DrawLine(Convert.ToSingle(x), Convert.ToSingle(maxY), Convert.ToSingle(x) - 4.0f, Convert.ToSingle(maxY) - 4.0f, myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x) - 4.0f, Convert.ToSingle(maxY) - 4.0f, Convert.ToSingle(x) + 8.0f, Convert.ToSingle(maxY) - 4.0f, myDXFFile, iColor, layer);
            DrawText(Convert.ToSingle(x) + 1.0f, Convert.ToSingle(maxY) - 4.0f, Convert.ToSingle(th), 0.0f, np, myDXFFile, iColor, layer);

            return true;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="z"></param>
        /// <param name="dg"></param>
        /// <param name="th"></param>
        /// <param name="np"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawNorthPoint3(double x, double y, double z, double dg, double th, string np, string myDXFFile, string layer)
        {
            int iColor = 7;
            List<PointF> vertices = new List<PointF>();
            PointF XY = new PointF(Convert.ToSingle(x), Convert.ToSingle(y));
            PointF XYm = new PointF(Convert.ToSingle(x + 3.0f), Convert.ToSingle(y + 6.0f));
            double x1, y1, xc, yc, x5, y5, x7, y7, xt, yt;
            vertices.Add(new PointF(Convert.ToSingle(x), Convert.ToSingle(y)));//p1 
            xt = x;
            yt = y - dg;

            // double brg = Math.PI - Math.PI / 6.0;
            x1 = x + 0.25 * dg;// dg * Math.Cos(brg);
            y1 = y - dg;// + dg * Math.Sin(brg);
            vertices.Add(new PointF(Convert.ToSingle(x1), Convert.ToSingle(y1)));//p2 at 150degrees
                                                 //brg = Math.PI + Math.PI / 6.0;
            x1 = x - 0.25 * dg;// + dg * Math.Cos(brg);
                               // y1 = y + dg * Math.Sin(brg);
            vertices.Add(new PointF(Convert.ToSingle(x1), Convert.ToSingle(y1)));//p3 at 210 degrees

            vertices.Add(new PointF(Convert.ToSingle(x), Convert.ToSingle(y)));//p1 again to colose triangle
            x1 = x;// + 2.0 * dg * Math.Cos(Math.PI);
            y1 = y - 2.0 * dg;// + 2.0 * dg * Math.Sin(Math.PI);
            vertices.Add(new PointF(Convert.ToSingle(x1), Convert.ToSingle(y1)));//p4

            DrawPolyLine(ref vertices, Convert.ToSingle(th), myDXFFile, iColor, layer); 

            xc = x;// + 0.5 * dg * Math.Cos(Math.PI);
            yc = y - 0.5 * dg;// + 0.5 * dg * Math.Sin(Math.PI);
            x5 = xc - 0.5 * dg;// + 0.5 * dg * Math.Cos(0.75 * Math.PI);
            y5 = yc;// + 0.5 * dg * Math.Sin(0.75 * Math.PI);
            x7 = xc + 0.5 * dg;// * Math.Cos(0.5 * Math.PI);
            y7 = yc;// + 0.5 * dg * Math.Sin(0.5 * Math.PI);

            DrawLine(Convert.ToSingle(x5), Convert.ToSingle(y5), Convert.ToSingle(x7), Convert.ToSingle(y7), myDXFFile, iColor, layer);
            DrawEllipse(0.8f, XY, XYm,  myDXFFile, iColor, layer);
            DrawCircle(0.05f * Convert.ToSingle(dg), Convert.ToSingle(xc), Convert.ToSingle(yc), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x5), Convert.ToSingle(y5), Convert.ToSingle(x7), Convert.ToSingle(y7), myDXFFile, iColor, layer);
            DrawText(Convert.ToSingle(xc) + 3.0f, Convert.ToSingle(yc) + 0.5f, Convert.ToSingle(th), 0.0f, np, myDXFFile, iColor, layer);
            return true;
        }

        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="rad"></param>
        /// <param name="th"></param>
        /// <param name="np"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        /// <returns></returns>
        public bool DrawNorthPoint2(double x, double y, double rad, double th, string np, string myDXFFile, string layer)
        {
            double XT = x - 2.0;
            double YT = y - 2.0;
            int iColor = 7;
            DrawCircle(Convert.ToSingle(rad), Convert.ToSingle(x), Convert.ToSingle(y), myDXFFile, iColor, layer);
            DrawText(Convert.ToSingle(XT) + 1.0f, Convert.ToSingle(YT), Convert.ToSingle(th), 0.0f, np, myDXFFile, iColor, layer);

            return true;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x1"></param>
        /// <param name="y1"></param>
        /// <param name="x2"></param>
        /// <param name="y2"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        /// <returns></returns>
        public int DXFBorder(double x1, double y1, double x2, double y2, string myDXFFile, string layer)
        {
            int iColor = 7;
            //plot border round the plan
            //     x1,y2                       x2, y2
            //      ____________________________
            //		|                          |
            //		|                          |
            //		|                          |
            //		|      map border          |
            //      |                          |
            //      |                          |
            //      |                          |
            //      |__________________________|
            //      x1, y1                      x2, y1

            DrawLine(Convert.ToSingle(x1), Convert.ToSingle(y1), Convert.ToSingle(x1), Convert.ToSingle(y2), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x1), Convert.ToSingle(y2), Convert.ToSingle(x2), Convert.ToSingle(y2), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x2), Convert.ToSingle(y2), Convert.ToSingle(x2), Convert.ToSingle(y1), myDXFFile, iColor, layer);
            DrawLine(Convert.ToSingle(x1), Convert.ToSingle(y1), Convert.ToSingle(x2), Convert.ToSingle(y1), myDXFFile, iColor, layer);

            string Title1 = "AutoCad Plotting Of TogoGraphicxGIS Output ";
            double size = 1.20;
            DrawText(Convert.ToSingle(x1), Convert.ToSingle(y2) + 23, Convert.ToSingle(size), 0.0f, Title1, myDXFFile, iColor, layer);
            string Title2 = "CopyRight: Kehinde O. A. Isijola, 2015";
            double yDelta = y1 - 30;
            DrawText(Convert.ToSingle(x1), Convert.ToSingle(y2) + 18, Convert.ToSingle(size), 0.0f, Title2, myDXFFile, iColor, layer);
            string dateCreate = DateTime.UtcNow.ToLongDateString();
            DrawText(Convert.ToSingle(x1), Convert.ToSingle(y2) + 13, Convert.ToSingle(size), 0.0f, dateCreate, myDXFFile, iColor, layer);
            string Title4 = "Eastings";
            size = 2.0;
            DrawText(Convert.ToSingle(x1) + 6.0f, Convert.ToSingle(y2) - 5.0f, Convert.ToSingle(size), 0.0f, Title4, myDXFFile, iColor, layer);
            string Title7 = " Northings";
            DrawText(Convert.ToSingle(x1) + 1.0f, Convert.ToSingle(y2) - 3.0f, Convert.ToSingle(size), -90.0f, Title7, myDXFFile, iColor, layer);
            return 5;
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="text"></param>
        /// <param name="dxf"></param>

        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="textArray"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        public void DrawTitleBlockMText(double x, double y, double th, double rot, ArrayList textArray, string myDXFFile, string layer)
        {
            int iColor = 7;
            DrawMText(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(th), Convert.ToSingle(rot), textArray, myDXFFile, iColor, layer);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="textArray"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        public void DrawAddressBlockMText(double x, double y, double th, double rot, ArrayList textArray, string myDXFFile, string layer)
        {
            int iColor = 7;
            DrawMText(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(th), Convert.ToSingle(rot), textArray, myDXFFile, iColor, layer);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="textArray"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        public void DrawBlockMText(double x, double y, double th, double rot, ArrayList textArray, string myDXFFile, string layer)
        {
            int iColor = 7;
            DrawMText(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(th), Convert.ToSingle(rot), textArray, myDXFFile, iColor, layer);
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="X"></param>
        /// <param name="Y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="Scale"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        public void DrawScaleGraphics(float X, float Y, float th, double rot, int Scale, string myDXFFile, string layer)
        {
       
            int iColor = 7;
            float l = 1.0f;
            DrawLine(X, Y - 21.0f, X + 35.0f, Y - 21.0f, myDXFFile, iColor, layer);// draw horizontals
            DrawLine(X, Y - 22.0f, X + 35.0f, Y - 22.0f, myDXFFile, iColor, layer);
            string s;
            bool drawsolid = false;
            double x1 = X, y1 = Y - 21.0, x2 = X, y2 = Y - 22.0;
            for (int i = 0; i <= 8; i++)
            {
                DrawLine(X, Y - 20.5f, X, Y - 22.0f, myDXFFile,iColor, layer);//draw verticals

                if (i == 0)
                {
                    l = 0.5f;
                    s = string.Format("{0:F0}m", Scale / 100.0); s.Trim();
                    drawsolid = true;
                }
                else if (i == 1)
                {
                    l = 0.5f;
                    s = string.Format("{0:F1}m", Scale / 200.0); s.Trim();
                    drawsolid = false;
                }
                else if (i == 2)
                {
                    l = 1.0f;// i == 2, 3, 4, etc
                    s = string.Format("{0:F0}m", (int)0 * (Scale / 100.0)); s.Trim();
                    drawsolid = true;
                }
                else// 3,4
                {
                    l = 1.0f;// i == 2, 3, 4, etc
                    s = string.Format("{0:F0}m", (int)((i - 2) * Scale / 100.0)); s.Trim();
                    drawsolid = !drawsolid;
                    if (i == 8)
                        drawsolid = false;

                }

                DrawText(X, Y - 20.0f, th, 90.0f, s, myDXFFile,iColor, layer);
                X = X + l * Scale / 100.0f;
                x2 = x1 + l * Scale / 100.0f;
                if (drawsolid)
                    DrawSolid(x1, y1, x2, y2, myDXFFile, layer);
                x1 = x1 + l * Scale / 100.0;
            }

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x1"></param>
        /// <param name="y1"></param>
        /// <param name="x2"></param>
        /// <param name="y2"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        public void DrawTaggedLines(float x1, float y1, float x2, float y2, float th, float rot, string txtString, string myDXFFile, string layer)
        {
            int iColor = 7;
            DrawLine(x1, y1, x2, y2, myDXFFile, iColor,  layer);// draw horizontals
            DrawText(x1, y1, th, rot, txtString, myDXFFile, iColor, layer);

        }


        /// <summary>
        /// Write same text string at intervals of points(x,y)i = 0, 1, ...
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>

        public void DrawTextOnPolyLine(ref List<PointF> vertexes, double th, double rot, string txtString, string myDXFFile, string layer)
        {
            
            foreach (PointF v3 in vertexes)
            {
                double x = v3.X;
                double y = v3.Y;
                int iColor = 7;
                DrawText(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(th), Convert.ToSingle(rot), txtString, myDXFFile, iColor, layer);
            }

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="dxf"></param>
        public void DrawToPaperSpace(string myDXFFile, string layer)
        {
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="xc"></param>
        /// <param name="yc"></param>
        /// <param name="mX"></param>
        /// <param name="mY"></param>
        /// <param name="vergeGap"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        public void DrawVerged(List<double> xc, List<double> yc, double mX, double mY, double vergeGap, string myDXFFile, string layer)
        {

            double x1, y1, x2, y2;
            double xv1, yv1, xv2, yv2;
            double xm = 0.0, ym = 0.0;
            int iColor = 7;
            Geometrical geom = new Geometrical();
            for (int c = 0; c < xc.Count - 1; c++)
            {
                xm += xc[c] / xc.Count - 1;// Can as well use yc.Count
                ym += yc[c] / xc.Count - 1;
            }
            // compute coordintes
            for (int i = 0; i < xc.Count - 1; i++)
            {
                x1 = xc[i];
                y1 = yc[i];
                x2 = xc[i + 1];
                y2 = yc[i + 1];
                angle dms1 = new angle(geom.BearingFromXY(xm, ym, x1, y1));
                angle dms2 = new angle(geom.BearingFromXY(xm, ym, x2, y2));
                double d1 = geom.DistanceFromXY(xm, ym, x1, y1) - vergeGap;
                double d2 = geom.DistanceFromXY(xm, ym, x2, y2) - vergeGap;
                xv1 = xm + d1 * Math.Cos(dms1.radianValue);
                xv2 = xm + d2 * Math.Cos(dms2.radianValue);
                yv1 = ym + d1 * Math.Sin(dms1.radianValue);
                yv2 = ym + d2 * Math.Sin(dms2.radianValue);
                DrawLine(Convert.ToSingle(xv1), Convert.ToSingle(yv1), Convert.ToSingle(xv2), Convert.ToSingle(yv2), myDXFFile, iColor, layer);
            }
        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="x"></param>
        /// <param name="y"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        public void DrawTaggedPoint(double x, double y, double th, double rot, string txtString, string myDXFFile, string layer)
        {
            int iColor = 7;
            DrawPoint(Convert.ToSingle(x), Convert.ToSingle(y), myDXFFile, iColor, layer);
            DrawText(Convert.ToSingle(x), Convert.ToSingle(y), Convert.ToSingle(th), Convert.ToSingle(rot), txtString, myDXFFile, iColor, layer);

        }
        /// <summary>
        /// This method draws a map symbol at point(x, y)
        /// Symbol object can be a hut, church, mosque
        /// Symbol will be represented in a polygon
        /// </summary>
        /// <param name="x">Starting point x</param>
        /// <param name="y">Starting point y</param>
        /// <param name="th"></param>
        /// <param name="rot">Rotation angle</param>
        /// <param name="txtString">text string describing symbol</param>
        /// <param name="dxf">dxf object</param>
        /// <param name="layer">symbol layer</param>
        /// <param name="writetxt">Option to write txtString</param>
        public void DrawSymbolObject(double x, double y, double th, double rot, string txtString, string myDXFFile, string layer, bool writetxt = false)
        {
            List<Point> p = new List<Point>();
            List<double> xx = new List<double>();
            List<double> yy = new List<double>();
            Geometrical geom = new Geometrical();
            int iColor = 7;
            switch (txtString)
            {
                case "School":
                    break;
                case "Mosque":
                    break;
                case "Hut":
                case "Settlement":
                    {
                        // compute hut points
                        xx.Add(x); // point 1
                        yy.Add(y); // point 1
                        x = x + 1.4 * Math.Cos(Math.PI / 4.0);
                        y = y + 1.4 * Math.Sin(Math.PI / 4);
                        xx.Add(x); // point 2
                        yy.Add(y); // point 2
                        x = x + 2.0 * Math.Cos(Math.PI);
                        y = y + 2.0 * Math.Sin(Math.PI);
                        xx.Add(x); // point 3
                        yy.Add(y); // point 3
                        x = x + 2.0 * Math.Cos(Math.PI * 1.5);
                        y = y + 2.0 * Math.Sin(Math.PI * 1.5);
                        xx.Add(x); // point 4
                        yy.Add(y); // point 4
                        x = x + 2.0 * Math.Cos(0.0);
                        y = y + 2.0 * Math.Sin(0);
                        xx.Add(x); // point 5
                        yy.Add(y); // point 5
                        DrawLine(Convert.ToSingle(xx[0]), Convert.ToSingle(yy[0]), Convert.ToSingle(xx[1]), Convert.ToSingle(yy[1]), myDXFFile, iColor, layer);// draw up
                        DrawLine(Convert.ToSingle(xx[1]), Convert.ToSingle(yy[1]), Convert.ToSingle(xx[4]), Convert.ToSingle(yy[4]), myDXFFile, iColor, layer);
                        DrawLine(Convert.ToSingle(xx[4]), Convert.ToSingle(yy[4]), Convert.ToSingle(xx[0]), Convert.ToSingle(yy[0]), myDXFFile, iColor, layer);

                        DrawLine(Convert.ToSingle(xx[1]), Convert.ToSingle(yy[1]), Convert.ToSingle(xx[2]), Convert.ToSingle(yy[2]), myDXFFile, iColor, layer);// draw down
                        DrawLine(Convert.ToSingle(xx[2]), Convert.ToSingle(yy[2]), Convert.ToSingle(xx[3]), Convert.ToSingle(yy[3]), myDXFFile, iColor, layer);
                        DrawLine(Convert.ToSingle(xx[3]), Convert.ToSingle(yy[3]), Convert.ToSingle(xx[4]), Convert.ToSingle(yy[4]), myDXFFile, iColor, layer);
                        DrawLine(Convert.ToSingle(xx[4]), Convert.ToSingle(yy[4]), Convert.ToSingle(xx[1]), Convert.ToSingle(yy[1]), myDXFFile, iColor, layer);

                    }
                    break;
                default:
                    break;
            }
            //            dxf.AddEntity(poly);
            if (writetxt)
                DrawText(Convert.ToSingle(x) + 10.0f, Convert.ToSingle(y), Convert.ToSingle(th), Convert.ToSingle(rot), txtString, myDXFFile, iColor, layer);

        }
        /// <summary>
        /// Draws a path eg foot path
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th">text height</param>
        /// <param name="rot">text rotation</param>
        /// <param name="txtString">text to write</param>
        /// <param name="dxf">dxf object</param>
        /// <param name="layer">layer of text</param>
        /// <param name="writetxt">option (true or false) to write text</param>
        /// 
        public void DrawPath(ref List<PointF> vertexes, double th, double rot, string txtString, string myDXFFile, string layer, bool writetxt = false)
        {
            int iColor = 7;
            DrawPolyLine(ref vertexes, Convert.ToSingle(th), myDXFFile, iColor, layer);
            if (writetxt)
                DrawText(vertexes[0].X + 10.0f, vertexes[0].Y, Convert.ToSingle(th), Convert.ToSingle(rot), txtString, myDXFFile, iColor, layer);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        /// <param name="writetxt"></param>
        public void DrawERoad(ref List<PointF> vertexes, double th, double rot, string txtString, string myDXFFile, string layer, bool writetxt = false)
        {
            int iColor = 7;
            DrawPolyLine(ref vertexes, Convert.ToSingle(th), myDXFFile, iColor, layer);

            if (writetxt)
                DrawText(vertexes[0].X + 10.0f, vertexes[0].Y, Convert.ToSingle(th), Convert.ToSingle(rot), txtString, myDXFFile, iColor, layer);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        /// <param name="writetxt"></param>
        public void DrawExRoad(ref List<PointF> vertexes, double th, double rot, string txtString, string myDXFFile, string layer, bool writetxt = false)
        {
            int iColor = 7;
            DrawPolyLine(ref vertexes, Convert.ToSingle(th), myDXFFile, iColor, layer);

            if (writetxt)
                DrawText(vertexes[0].X + 10.0f, vertexes[0].Y, Convert.ToSingle(th), Convert.ToSingle(rot), txtString, myDXFFile, iColor, layer);

        }
        /// <summary>
        /// 
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>

        /// <param name="layer"></param>
        /// <param name="writetxt"></param>
        public void DrawPRoad(ref List<PointF> vertexes, double th, double rot, string txtString, string myDXFFile, string layer, bool writetxt = false)
        {
            int iColor = 7;
            DrawPolyLine(ref vertexes, Convert.ToSingle(th), myDXFFile, iColor, layer);

            if (writetxt)
                DrawText(vertexes[0].X + 10.0f, vertexes[0].Y, Convert.ToSingle(th), Convert.ToSingle(rot), txtString, myDXFFile, iColor, layer);

        }
        /// <summary>
        /// Use to draw foliage, bushes, etc
        /// </summary>
        /// <param name="vertexes"></param>
        /// <param name="th"></param>
        /// <param name="rot"></param>
        /// <param name="txtString"></param>
        /// <param name="dxf"></param>

        private int GetTextWidth(double th, string text, String ftStr)
        {

            //   TextStyle style = new TextStyle("Arial");
            Font font = new Font(ftStr, (float)th, GraphicsUnit.Millimeter);
            Size size = TextRenderer.MeasureText(text, font);
            return size.Width;
        }
        private int GetTextWidth(double th, ArrayList textArray, String ftStr)
        {
            int largestindex = 0;
            for (int i = 0; i < textArray.Count - 1; i++)
                if (textArray[largestindex].ToString().Length < textArray[i].ToString().Length)
                    largestindex = i;

            Font font = new Font(ftStr, (float)th, GraphicsUnit.Millimeter);
            Size size = TextRenderer.MeasureText(textArray[largestindex].ToString(), font);
            return size.Width;
        }



        /// <summary>
        ///     The menu listener.
        /// </summary>
        public class angle
        {
            //   const double PI = 3.1415926535897932384626433832795;
            const double DEGREE_TO_RADIAN = (Math.PI / 180.0);
            const double RADIAN_TO_DEGREE = (180.0 / Math.PI);
            private int minute = 0;
            private int degree = 0;
            private double second = 0;
            private double radian = 0;
            /// <summary>
            /// 
            /// </summary>
            public int degreeValue = 0;
            /// <summary>
            /// 
            /// </summary>
            public int minuteValue = 0;
            /// <summary>
            /// 
            /// </summary>
            public double secondValue = 0;
            /// <summary>
            /// 
            /// </summary>
            public double radianValue = 0;
            /// <summary>
            /// 
            /// </summary>
            public angle()
            {
                //
                // TODO: Add constructor logic here
                //
            }
            /// <summary>
            /// 
            /// </summary>
            /// <param name="str"></param>
            public angle(string str)
            {
                atodms(str);

            }
            /// <summary>
            /// constructor with radian argument
            /// </summary>
            /// <param name="r"></param>
            public angle(double r)
            {
                r2dms(r);
            }

            /// <summary>
            /// 
            /// </summary>
            /// <param name="str"></param>
            public void atodms(string str)
            {
                //converts angle string in dms to radian and dms components

                string[] arr = str.Split(' ');
                degree = Convert.ToInt32(arr[0]);
                minute = Convert.ToInt32(arr[1]);
                second = Convert.ToDouble(arr[2]);
                radian = Convert.ToDouble(degree) + Convert.ToDouble(minute) / 60.0 + second / 3600.0;
                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;
            }
            /// <summary>
            /// converts radians to dms as string
            /// </summary>
            /// <param name="rad"></param>
            /// <returns></returns>
            public string rtodms(double rad)
            {

                r2dms(rad);
                string result;

                result = degree.ToString("000°") + " " + minute.ToString("00") + "' " + second.ToString("00") + '"';
                return result;

            }
            /// <summary>
            /// converts radians to dms as string
            /// </summary>
            /// <param name="rad"></param>
            private void r2dms(double rad)
            {

                double de, mi, r = rad;// duplicate
                r = r * RADIAN_TO_DEGREE;// convert to whole degree
                radian = rad;

                r = Math.Abs(r);// change to +ve
                de = Math.Truncate(r);

                mi = Math.Truncate((r - de) * 60.0);// rest part in radian convert to minutes

                second = (60.0 * ((r - de) * 60.0 - mi));// rest as second
                degree = Convert.ToInt16(de);
                minute = Convert.ToInt16(mi);

                if ((minute == 60) && (second == 0.0))
                {
                    degree++;
                    minute = 0;
                }


                if (minute >= 59.0)
                {
                    if (second >= 59.0)
                    {
                        second = 0.0;
                        minute = 0;
                        degree++;
                    }
                }
                else if (minute < 59.0)
                {
                    if (second > 59.0)
                    {
                        second = 0.0;
                        minute++;
                    }
                }

                degreeValue = degree;
                minuteValue = minute;
                secondValue = second;
                radianValue = radian;

            }
        }
        /// <summary>
        ///  Geometry class definition
        /// </summary>
        public class Geometrical
        {
            //     const double PI = 3.1415926535897932384626433832795;
            const double DEGREE_TO_RADIAN = (Math.PI / 180.0);
            const double RADIAN_TO_DEGREE = (180.0 / Math.PI);
            /// <summary>
            ///  creates instance of geometry class.
            /// </summary>
            public Geometrical()
            {
            }
            /// <summary>
            ///  Compute Bearing angle points 1 to point2 
            ///  x1, y1 coordinates of point 1
            ///  x2, y2 coordinates of point2
            /// </summary>
            public double BearingFromXY(double x1, double y1, double x2, double y2)
            {
                //compute bearing from x1, y1, x2, y2
                double dx, dy, rd;
                dx = x2 - x1;
                dy = y2 - y1;
                rd = 0.0;

                if (dy > 0.0) // convert to wcb
                {
                    rd = Math.Atan(dx / dy);
                    if (dx == 0.0)
                        return 0.0;
                    else if (dx > 0.0)
                        return rd;
                    else if (dx < 0.0)
                        return 2.0 * Math.PI + rd;
                }
                else if (dy == 0.0)
                {
                    if (dx == 0.0)
                        return 0.0;
                    else if (dx > 0.0)
                        return 0.5 * Math.PI;
                    else if (dx < 0.0)
                        return 1.5 * Math.PI;
                }
                else // if(dy < 0.0)
                {
                    rd = Math.Atan(dx / dy);
                    if (dx == 0.0)
                        return Math.PI;
                    else if (dx > 0.0)
                        return Math.PI + rd;
                    else if (dx < 0.0)
                        return Math.PI + rd;
                }
                return 0;
            }
            /// <summary>
            ///  Computs Distance points 1 to point2 
            ///  x1, y1 coordinates of point 1
            ///  x2, y2 coordinates of point2
            /// </summary>
            public double DistanceFromXY(double x1, double y1, double x2, double y2)
            {
                return Math.Sqrt(Math.Pow(x2 - x1, 2.0) + Math.Pow(y2 - y1, 2.0));
            }
            /// <summary>
            ///  Compute Anticlockwise angle from points 1 to point2 
            ///  x1, y1 coordinates of point 1
            ///  x2, y2 coordinates of point2
            /// </summary>
            public double AntiClockwiseAngleFromXY(double x1, double y1, double x2, double y2)
            {
                //compute anticlockwise angle from x1, y1, x2, y2
                // x - azis zero, up is 90
                double dx, dy, rd;
                dx = x2 - x1;
                dy = y2 - y1;
                rd = 0.0;

                if (dy > 0.0) // convert to wcb
                {
                    rd = Math.Tan(dy / dx);
                    if (dx > 0.0)
                        return rd;
                    else if (dx < 0.0)
                        return Math.PI + rd;
                }
                else if (dy == 0.0)
                {
                    if (dx >= 0.0)
                        return 0.0;
                    else if (dx < 0.0)
                        return Math.PI;
                }
                else // if(dy < 0.0)
                {
                    rd = Math.Tan(dy / dx);
                    if (dx > 0.0)
                        return rd;
                    else if (dx < 0.0)
                        return rd - Math.PI;
                }
                return 0;
            }
        }

    }
}