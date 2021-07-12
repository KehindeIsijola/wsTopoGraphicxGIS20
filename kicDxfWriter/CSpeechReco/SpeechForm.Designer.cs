namespace SpeechRecognizer
{
    partial class SpeechForm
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
            System.ComponentModel.ComponentResourceManager resources = new System.ComponentModel.ComponentResourceManager(typeof(SpeechForm));
            this.txtSpeech = new System.Windows.Forms.TextBox();
            this.prgLevel = new System.Windows.Forms.ProgressBar();
            this.SuspendLayout();
            // 
            // txtSpeech
            // 
            this.txtSpeech.BackColor = System.Drawing.Color.White;
            this.txtSpeech.Location = new System.Drawing.Point(12, 12);
            this.txtSpeech.Name = "txtSpeech";
            this.txtSpeech.Size = new System.Drawing.Size(143, 20);
            this.txtSpeech.TabIndex = 0;
            // 
            // prgLevel
            // 
            this.prgLevel.Location = new System.Drawing.Point(178, 8);
            this.prgLevel.Name = "prgLevel";
            this.prgLevel.Size = new System.Drawing.Size(124, 23);
            this.prgLevel.TabIndex = 1;
            // 
            // SpeechForm
            // 
            this.AccessibleRole = System.Windows.Forms.AccessibleRole.Window;
            this.AutoScaleDimensions = new System.Drawing.SizeF(6F, 13F);
            this.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Font;
            this.BackColor = System.Drawing.Color.FromArgb(((int)(((byte)(255)))), ((int)(((byte)(128)))), ((int)(((byte)(128)))));
            this.ClientSize = new System.Drawing.Size(317, 38);
            this.Controls.Add(this.prgLevel);
            this.Controls.Add(this.txtSpeech);
            this.Icon = ((System.Drawing.Icon)(resources.GetObject("$this.Icon")));
            this.MaximizeBox = false;
            this.MinimizeBox = false;
            this.Name = "SpeechForm";
            this.Text = "InProcess Voice";
            this.TopMost = true;
            this.ResumeLayout(false);
            this.PerformLayout();

        }

        #endregion

        public System.Windows.Forms.TextBox txtSpeech;
        public System.Windows.Forms.ProgressBar prgLevel;
    }
}