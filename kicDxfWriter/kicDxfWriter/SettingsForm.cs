using System;
using System.Collections.Generic;
using System.Collections;
using System.ComponentModel;
using System.Drawing;
using System.Drawing.Text;
using System.Windows.Forms;
using PropertyGridEx;
using System.Xml;
using Microsoft.VisualBasic;
using System.Drawing.Design;

namespace kicDxfWriter
{
    public partial class PropertiesForm : Form
    {
        private Double[] textSize = { 1.0f, 1.2f, 1.5f, 2.0f };
        private int[] mapScale = {250, 500, 1000, 2000, 3000, 4000, 5000, 1000, 20000};
        private string[] Units = { "m", "mm", "cm", "ft", "yard" };
        private string[] PointSize = { "0 Dot", "1 Empty", "2 Plus", "3 Cross", "4 Line", "32 CircleDot", "33 CircleEmpty", "34 CirclePlus", "35 CircleCross", "36 CircleLine", "64 SquareDot", "65 SquareEmpty", "66 SquarePlus", "67 SquareCross", "68 SquareLine", "96 CircleSquareDot", "97 CircleSquareEmpty", "98 CircleSquarePlus", "99 CircleSquareCross", "100 CircleSquareLine" };
        int iScale = 500;
        [Obsolete]
        protected XmlDataDocument document = null;
        public bool bSaveAutoCadDefault = false;
        Dictionary<string, object> arraylist;
        [Serializable()]
        public class MyOwnClass
        {
            private int iValue = 0;
            private string sText;
            public MyOwnClass(string Text, int Value)
            {
                sText = Text;
                iValue = Value;
            }
            public int Value
            {
                get
                {
                    return iValue;
                }
                set
                {
                    iValue = value;
                }
            }
            public string Text
            {
                get
                {
                    return sText;
                }
                set
                {
                    sText = value;
                }
            }
        }

        public class MyStringConverter : MultilineStringConverter
        {

            public override object ConvertTo(System.ComponentModel.ITypeDescriptorContext context, System.Globalization.CultureInfo culture, object value, System.Type destinationType)
            {
                return "(My multiline string editor)";
            }
        }

        public class MyEditor : System.Drawing.Design.UITypeEditor
        {
            public override UITypeEditorEditStyle GetEditStyle(ITypeDescriptorContext context)
            {
                if (context != null && context.Instance != null)
                {
                    if (!context.PropertyDescriptor.IsReadOnly)
                    {
                        return UITypeEditorEditStyle.Modal;
                    }
                }
                return UITypeEditorEditStyle.None;
            }

            [RefreshProperties(RefreshProperties.All)]
            public override object EditValue(ITypeDescriptorContext context, System.IServiceProvider provider, object value)
            {
                if (context == null || provider == null || context.Instance == null)
                {
                    return base.EditValue(provider, value);
                }
                if (Interaction.MsgBox("Please answer me", MsgBoxStyle.Information | MsgBoxStyle.YesNo, "Question") == MsgBoxResult.Yes)
                {
                    value = true;
                }
                else
                {
                    value = false;
                }
                return value;
            }
        }

        public class MyTypeConverter : Int32Converter
        {
            private bool bMsgboxIsVisible = false;
            public override object ConvertFrom(System.ComponentModel.ITypeDescriptorContext context, System.Globalization.CultureInfo culture, object value)
            {
                try
                {
                    return base.ConvertFrom(context, culture, value);
                }
                catch (Exception ex)
                {
                    if (!bMsgboxIsVisible)
                    {
                        bMsgboxIsVisible = true;
                        Interaction.MsgBox("Custom Message: " + ex.Message, MsgBoxStyle.Exclamation, "Custom message");
                    }
                    bMsgboxIsVisible = false;
                    return context.PropertyDescriptor.GetValue(this);
                }
            }
        }

        public PropertiesForm(ref Dictionary<string, object> objectList)
        {
            arraylist = new Dictionary<string, object>(objectList);
            InitializeComponent();
        }

        private void PropertiesForm_Load(object sender, EventArgs e)
        {
            FillPropertyGrid1();

        }

        private void FillPropertyGrid1()
        {


            Properties.ShowCustomProperties = true;
            Properties.Item.Clear();
            Properties.Visible = true;
            // Simple properties
            //           foreach (string s in arraylist.Keys)
            //           {
            //               object o = arraylist[s];
            // Properties.Item.Add(s, arraylist[s], false
            //           }
            //   bool IsReadOnly = true;

            #region Modifiable Items
            Properties.Item.Add("BorderGap", 10, false, "Survey Plan Grid Item", "AutoCad Drawing Border Gap", true);
            Properties.Item.Add("GridInterval (X, Y)", new Point(50, 50), false, "Survey Plan Grid Item", "Survey Plan Grid Interval in X and Y", true);
            
            Properties.Item.Add("PointStyle", 64, false, "AutoCad Drawing Parameter", "Point Style of BeaconId", true);
            Properties.Item[Properties.Item.Count - 1].Choices = new CustomChoices(PointSize, false);

            Properties.Item.Add("Plan Number", "OG/0807/2019/15", false, "Survey Plan", "Survey Plan Item", true);
            Properties.Item.Add("SurveysName", "Kehinde O. Isijola, B.SC(Hons), M.SC, FNIS", false, "Survey Plan Item", "Name and Qualification Of Surveyor", true);
            Properties.Item.Add("Title", "Kehinde O. Isijola", false, "Survey Plan Item", "Title Of Property Of Survey", true);
            Properties.Item.Add("Locality", "No 13/17 Kehinde Isijola Avenue, Mowe", false, "Survey Plan Item", "Locality Of Property Of Survey", true);
            Properties.Item.Add("LGA", "Obafemi/Owode Local Govt. Area", false, "Survey Plan Item", "Local Government Area Of Property Of Survey", true);
            Properties.Item.Add("State/Province/Region", "Ogun", false, "Survey Plan Item", "State Of Property Of Survey", true);
            Properties.Item.Add("DateOfSurvey", new DateTime(DateAndTime.Today.Ticks), false, "Survey Plan Item", "Date Of Survey", true);
            Properties.Item.Add("Graphic Scale 1:", 500, false, "Survey Plan Item", "Scale Of Survey Drawing", true);
            Properties.Item[Properties.Item.Count - 1].Choices = new CustomChoices(mapScale, false);
            Properties.Item.Add("Show Area", true, false, "Survey Plan Item", "Select true of false to include Area in Drawing ", true);
            Properties.Item.Add("Show Area Listing", true, false, "Survey Plan Item", "Select true of false to include Area Listing in Drawing ", true);
            Properties.Item.Add("RefPlanNo", "XXXXXXX", false, "Survey Plan Item", "Reference Plan Number", true);
            Properties.Item.Add("Designation", "Principal Surveyor", false, "Survey Plan Item", "Designation Of Surveyor on the Drawing", true);
            Properties.Item.Add("SurveyorsAdd", "Kehinde Isijola And Co;Block D Plot 2 Road F;Sparklight Estate;Km2, Lagos-Ibadan Express Road;Isheri, Ogun State;Tel:08033027256", false, "Survey Plan Item", "Use here to Enter Survey Office Address", true);
            Properties.Item.Add("PhoneNo", "08033027256", false, "Survey Plan Item", "Use here to Enter Survey Office Address", true);
            Properties.Item.Add("RegistrationNo", "08033027256", false, "Survey Plan Item", "Use here to Enter Survey Office Address", true);
            Properties.Item.Add("CoordinatesOrigin", "UTM Zone31", false, "Survey Plan Item", "Coordinates Origin", true);
            ArrayList str = new ArrayList();
            for (int zone = 1; zone < 61; zone++)
            {
                str.Add(zone.ToString("00 (UTMZone)"));
            }
            Properties.Item[Properties.Item.Count - 1].Choices = new CustomChoices(str, false);
            Properties.Item.Add("DistanceUnit", "m", false, "Survey Plan Item", "Unit Of Length", true);
            Properties.Item[Properties.Item.Count - 1].Choices = new CustomChoices(Units, false);
            Properties.Item.Add("ListDivisons", "3", false, "Survey Plan Item", "No of divisions of Area Listing", true);
            Properties.Item.Add("OutputFolder", "C:\\Users\\KEHINDE ISIJOLA\\Documents\\kicDxfWriter\\", false, "Survey Plan Item", "Output folder", true);
            Properties.Item.Add("PerBlockListing", true, false, "Survey Plan Item", "Select true of false to list plots per block", true);
            #endregion
            #region readonly items
            Properties.Item.Add("dbTextSize", 0.4 *iScale/500, true, "Survey Plan Text Item", "Distance And Bearing Text Size", true);
            Properties.Item.Add("beaconIdTextSize", 0.6 * iScale / 500, true, "Survey Plan Text Item", "Beacon Id Text Size", true);
            Properties.Item.Add("coordTextSize", 1.5 * iScale / 500, true, "Survey Plan Text Item", "Coordinates Text Size", true);
            Properties.Item.Add("PlanNoTextSize", 1.5 * iScale / 500, true, "Survey Plan Text Item", "Plan Number Text Size", true);
            Properties.Item.Add("SurNameTextSize", 1.5 * iScale / 500, true, "Survey Plan Text Item", "Text Size for the Name of Surveyor", true);
            Properties.Item.Add("DateTextSize", 1.5 * iScale / 500, true, "Survey Plan Text Item", "Date Text Size", true);
            Properties.Item.Add("TitleTextSize", 2.0 * iScale / 500, true, "Survey Plan Text Item", "Title Of Property Text Size", true);
            Properties.Item.Add("TitleBuddyTextSize", 1.5 * iScale / 500, true, "Survey Plan Text Item", "Title Associated Items Text Size", true);
            Properties.Item.Add("OrientationTextSize", 1.2 * iScale / 500, true, "Survey Plan Text Item", "Orientation Items Text Size", true);
            Properties.Item.Add("ScaleTextSize", 1.2 * iScale / 500, true, "Survey Plan Text Item", "Graphic Scale Text Size", true);
            Properties.Item.Add("BlockPlotTextSize", 1.0 * iScale / 500, true, "Survey Plan Text Item", "Block And Plot Notation Text Size", true);
            Properties.Item.Add("AreaListingTextSize", 1.0 * iScale / 500, true, "Survey Plan Text Item", "Text Size For Area Listing", true);
            Properties.Item.Add("AreaTextSize", 1.0 * iScale / 500, true, "Survey Plan Text Item", "Text Size For Area", true);
            Properties.Item.Add("OtherPlanItemsTextSize", 1.2 * iScale / 500, true, "Survey Plan Text Item", "Text Size for other items", true);
            using (InstalledFontCollection fontsCollection = new InstalledFontCollection())
            {
                FontFamily[] fontFamilies = fontsCollection.Families;
                ArrayList fonts = new ArrayList();
                foreach (FontFamily font in fontFamilies)
                {
                    fonts.Add(font.Name);
                }
                Properties.Item.Add("txtFont", "Times New Roman", false, "Font Item", "Font for Text in Dxf File", true);
                Properties.Item[Properties.Item.Count - 1].Choices = new CustomChoices(fonts, false);
              //  Properties.Item.Add("Font", "Arial", false, "Font Item", "Font for Text in Dxf File", true);
              //  Properties.Item[Properties.Item.Count - 1].Choices = new CustomChoices(fonts, false);
            }
            #endregion
            Properties.Refresh();

        }

        private void ScaleElements(int iScale)
        {
            arraylist["dbTextSize"] = 0.4 * iScale / 500;
            arraylist["beaconIdTextSize"] = 0.6 * iScale / 500;
            arraylist["coordTextSize"] = 1.5 * iScale / 500;
            arraylist["PlanNoTextSize"] = 1.5 * iScale / 500;
            arraylist["SurNameTextSize"] = 1.5 * iScale / 500;
            arraylist["DateTextSize"] = 1.5 * iScale / 500;
            arraylist["TitleTextSize"] = 2.0 * iScale / 500;
            arraylist["TitleBuddyTextSize"] = 1.5 * iScale / 500;
            arraylist["OrientationTextSize"] = 1.2 * iScale / 500;
            arraylist["ScaleTextSize"] = 1.2 * iScale / 500;
            arraylist["BlockPlotTextSize"] = 1.0 * iScale / 500;
            arraylist["AreaListingTextSize"] = 1.0 * iScale / 500;
            arraylist["AreaTextSize"] = 1.0 * iScale / 500;
            arraylist["OtherPlanItemsTextSize"] = 1.2 * iScale / 500;

        }
        private void Properties_PropertyValueChanged(Object s, PropertyValueChangedEventArgs e)
        {

            bSaveAutoCadDefault = false;
            string message = e.ChangedItem.Label;
            var Label = e.ChangedItem.Label.Trim();
            string str = e.ChangedItem.Value.ToString();

            if (str.Contains(" "))
            {
                string[] s0 = str.Split();
                arraylist[Label] = s0[0];
            }
            else
            {
                arraylist[Label] = str;
            }

            if(Label == "Graphic Scale 1:")
            {
                ScaleElements(Convert.ToInt32(str));
            }
            bSaveAutoCadDefault = true;
            Properties.Update();

            #region commentedElements

            /*
                        if (Label.Equals("BorderGap"))
                        {
                        }
                        else if (Label ==  "Plan Number")
                        {
                            arraylist[Label] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "SurveysName")
                        {
                            arraylist[Label] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "Title")
                        {
                            arraylist[3] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "Locality")
                        {
                            arraylist[4] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "LGA")
                        {
                            arraylist[5] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "State/Province/Region")
                        {
                            arraylist[6] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "DateOfSurvey")
                        {
                            arraylist[7] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "Graphic Scale 1:")
                        {
                            arraylist[8] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "dbTextSize")
                        {
                            arraylist[9] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "beaconIdTextSize")
                        {
                            arraylist[10] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "coordTextSize")
                        {
                            arraylist[11] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "PlanNoTextSize")
                        {
                            arraylist[12] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "SurNameTextSize")
                        {
                            arraylist[13] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "DateTextSize")
                        {
                            arraylist[14] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "TitleTextSize")
                        {
                            arraylist[15] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "TitleBuddyTextSize")
                        {
                            arraylist[16] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "PointStyle")
                        {
                            arraylist[17] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "OrientationTextSize")
                        {
                            arraylist[18] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "ScaleTextSize")
                        {
                            arraylist[19] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "BlockPlotTextSize")
                        {
                            arraylist[20] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "GridInterval (X, Y)")
                        {
                            Point pt = (Point)e.ChangedItem.Value;   
                            ss = e.ChangedItem.Value.ToString();
                            arraylist[21] = pt.Y.ToString();
                            arraylist[22] = pt.X.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "Show Area")
                        {
                            int bInt = 1;
                            if (!(bool)e.ChangedItem.Value)
                                bInt = 0;
                                arraylist[23] = bInt.ToString();
                                bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "AreaListingTextSize")
                        {
                            arraylist[24] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "AreaTextSize")
                        {
                            arraylist[25] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "OtherPlanItemsTextSize")
                        {
                            arraylist[26] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "RefPlanNo")
                        {
                            arraylist[27] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "Designation")
                        {
                            arraylist[28] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label.Equals("DistanceUnit"))
                        {
                           arraylist[29] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "CoordinatesOrigin")
                        {
                            arraylist[30] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
                        else if (Label ==  "SurveyorsAdd")
                        {
                            arraylist[31] = e.ChangedItem.Value.ToString();
                            ss = e.ChangedItem.Value.ToString();
                            bSaveAutoCadDefault = true;
                        }
            */
            #endregion
        }

        private void Properties_Click(object sender, EventArgs e)
        {

        }
    }
}
