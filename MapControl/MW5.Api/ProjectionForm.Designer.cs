namespace MW5.Api
{
    partial class ProjectionForm
    {
        /// <summary>
        /// Required designer variable.
        /// </summary>
        private System.ComponentModel.IContainer components = null;

        /// <summary>
        /// Clean up any resources being used.
        /// </summary>
        /// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
        protected override void Dispose(bool disposing)
        {
            if (disposing && (components != null))
            {
                components.Dispose();
            }
            base.Dispose(disposing);
        }

        #region Windows Form Designer generated code

        /// <summary>
        /// Required method for Designer support - do not modify
        /// the contents of this method with the code editor.
        /// </summary>
        private void InitializeComponent()
        {
            this.projectionControl1 = new MW5.Api.ProjectionControl();
            this.SuspendLayout();
            // 
            // projectionControl1
            // 
            this.projectionControl1.Location = new System.Drawing.Point(29, 12);
            this.projectionControl1.Name = "projectionControl1";
            this.projectionControl1.Size = new System.Drawing.Size(491, 444);
            this.projectionControl1.TabIndex = 0;
            this.projectionControl1.Load += new System.EventHandler(this.projectionControl1_Load);
            // 
            // ProjectionForm
            // 
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.ClientSize = new System.Drawing.Size(532, 468);
            this.Controls.Add(this.projectionControl1);
            this.Name = "ProjectionForm";
            this.Text = "ProjectionForm";
            this.ResumeLayout(false);

        }

        #endregion

        private ProjectionControl projectionControl1;
    }
}