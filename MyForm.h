#pragma once

namespace winForm3 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
		}

	protected:
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::PictureBox^ pictureBox1;



    protected:

	private:
		
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		
		void InitializeComponent(void)
		{
            this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
            this->SuspendLayout();
            // 
            // pictureBox1
            // 
            this->pictureBox1->Location = System::Drawing::Point(12, 12);
            this->pictureBox1->Name = L"pictureBox1";
            this->pictureBox1->Size = System::Drawing::Size(652, 551);
            this->pictureBox1->TabIndex = 0;
            this->pictureBox1->TabStop = false;
            this->pictureBox1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::pictureBox1_Paint);
            // 
            // MyForm
            // 
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(676, 565);
            this->Controls->Add(this->pictureBox1);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Name = L"MyForm";
            this->Text = L"Графики y=f(x)";
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
            this->ResumeLayout(false);

        }
#pragma endregion

	private:
		int l, b, h, w;

	private: System::Void pictureBox1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
	
		h = pictureBox1->Height;   
		w = pictureBox1->Width;    
		int centerX = w / 2;
		int centerY = h / 2;

        e->Graphics->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
        System::Drawing::Font^ bigFont = gcnew System::Drawing::Font("Arial", 11, FontStyle::Regular);
        System::Drawing::Font^ smallFont = gcnew System::Drawing::Font("Arial", 6.5, FontStyle::Regular);
        Pen^ axisPen = gcnew Pen(Color::Black, 1.5f);
        Pen^ tickPen = gcnew Pen(Color::Black, 1.0f);
        Pen^ gridPen = gcnew Pen(Color::LightGray, 0.5f);
        gridPen->DashStyle = System::Drawing::Drawing2D::DashStyle::Dot;
        Pen^ graphPen1 = gcnew Pen(Color::Black, 2);
        Pen^ graphPen2 = gcnew Pen(Color::Red, 1.5);
        graphPen2->EndCap = System::Drawing::Drawing2D::LineCap::Round;

        int tickSize = 8;  
        int stepX = w / 20;
        int stepY = h / 20;

        int axisEndX = w - 25; 
        int axisEndY = 25;     

        for (int x = centerX + stepX; x < w; x += stepX) {
            e->Graphics->DrawLine(gridPen, x, 0, x, h);
        }
        for (int x = centerX - stepX; x > 0; x -= stepX) {
            e->Graphics->DrawLine(gridPen, x, 0, x, h);
        }
        for (int y = centerY + stepY; y < h; y += stepY) {
            e->Graphics->DrawLine(gridPen, 0, y, w, y);
        }
        for (int y = centerY - stepY; y > 0; y -= stepY) {
            e->Graphics->DrawLine(gridPen, 0, y, w, y);
        }

        e->Graphics->DrawLine(axisPen, 0, centerY, w, centerY); 
        e->Graphics->DrawLine(axisPen, centerX, 0, centerX, h);   

        e->Graphics->DrawLine(axisPen, w - 20, centerY + 8, w, centerY);
        e->Graphics->DrawLine(axisPen, w - 20, centerY - 8, w, centerY);
        e->Graphics->DrawLine(axisPen, centerX - 8, 20, centerX, 0);
        e->Graphics->DrawLine(axisPen, centerX + 8, 20, centerX, 0);

        e->Graphics->DrawString("X", this->Font, Brushes::Black, w - 10, centerY - 20);
        e->Graphics->DrawString("Y", this->Font, Brushes::Black, centerX + 12, 3);

        for (int x = centerX + stepX; x < axisEndX; x += stepX) {
            e->Graphics->DrawLine(tickPen, x, centerY - tickSize, x, centerY + tickSize);
            String^ label = ((x - centerX) / stepX).ToString();
            e->Graphics->DrawString(label, smallFont, Brushes::Black, x - 5, centerY + 8.5);
        }
        for (int x = centerX - stepX; x > 0; x -= stepX) {
            e->Graphics->DrawLine(tickPen, x, centerY - tickSize, x, centerY + tickSize);
            String^ label = ((x - centerX) / stepX).ToString();
            e->Graphics->DrawString(label, smallFont, Brushes::Black, x - 5, centerY + 8.5);
        }

        for (int y = centerY + stepY; y < h; y += stepY) {
            e->Graphics->DrawLine(tickPen, centerX - tickSize, y, centerX + tickSize, y);
            String^ label = (-(y - centerY) / stepY).ToString();
            e->Graphics->DrawString(label, smallFont, Brushes::Black, centerX + 8.5, y - 6);
        }
        for (int y = centerY - stepY; y > axisEndY; y -= stepY) {
            e->Graphics->DrawLine(tickPen, centerX - tickSize, y, centerX + tickSize, y);
            String^ label = (-(y - centerY) / stepY).ToString();
            e->Graphics->DrawString(label, smallFont, Brushes::Black, centerX + 8.5, y - 6);
        }

        e->Graphics->DrawString("0", smallFont, Brushes::Black, centerX + 3, centerY + 3);

        e->Graphics->DrawString("--- y = 1/(3x^2+2x+1)", bigFont, Brushes::Black, 10, 10);
        e->Graphics->DrawString("--- x = cos^3(t)\n--- y = sin^3(t)", bigFont, Brushes::Red, 10, 40);

        double x1 = -15, x2 = 15, dx = 0.001;
        double y1 = 1 / (3 * (-5) * (-5) + 2 * (-5) + 1);
        double y2 = 1 / (3 * 5 * 5 + 2 * 5 + 1);

        double x = x1, y;
        while (x <= x2)
        {
            y = 1 / (3 * x * x + 2 * x + 1);
            if (y < y1) y1 = y;
            if (y > y2) y2 = y;
            x += dx;
        }

        double my = 0.5 * h / (y2 - y1);
        double mx = w / (x2 - x1);

        x = x1;
        y1 = 1 / (3 * x1 * x1 + 2 * x1 + 1);
        x += dx;

        while (x <= x2)
        {
            y = 1 / (3 * x * x + 2 * x + 1);
            e->Graphics->DrawLine(graphPen1, (int)(x1 * mx + centerX), (int)(centerY - y1 * my),
                (int)(x * mx + centerX), (int)(centerY - y * my));
            x1 = x;
            y1 = y;
            x += dx;
        }

        x1 = -15; x2 = 15;
        double dt = 0.001;
        y1 = -15;
        y2 = 15;

        my = h / (y2 - y1);
        mx = w / (x2 - x1);

        double t = 0;
        x1 = Math::Cos(t) * Math::Cos(t) * Math::Cos(t) * 1.3;
        y1 = Math::Sin(t) * Math::Sin(t) * Math::Sin(t) * 1.3;
        t += dt;

        while (t <= 2 * 3.14)
        {
            x = Math::Cos(t) * Math::Cos(t) * Math::Cos(t) * 1.3;
            y = Math::Sin(t) * Math::Sin(t) * Math::Sin(t) * 1.3;
            e->Graphics->DrawLine(graphPen2, (int)(x1 * mx + centerX), (int)(centerY - y1 * my),
                (int)(x * mx + centerX), (int)(centerY - y * my));
            t += dt;
            x1 = x;
            y1 = y;
        }

        delete bigFont;
        delete smallFont;
        delete axisPen;
        delete tickPen;
        delete gridPen;
        delete graphPen1;
        delete graphPen2;
    }

};
}
