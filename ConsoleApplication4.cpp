#include "pch.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;


public ref class Shape abstract {
public:
    virtual double Area() abstract;
    virtual double Perimeter() abstract;
    virtual void Print() { Console::WriteLine("{0}", ToString()); }
    virtual String^ ToString() override {
        return String::Format("Shape: A={0:F2}, P={1:F2}", Area(), Perimeter());
    }
    virtual String^ Serialize() abstract;
    static Shape^ Deserialize(String^ line);
};

public ref class Circle sealed : public Shape {
    double r;
public:
    Circle(double r) {
        if (r <= 0) throw gcnew ArgumentOutOfRangeException("r");
        this->r = r;
    }

    virtual double Area() override { return Math::PI * r * r; }
    virtual double Perimeter() override { return 2 * Math::PI * r; }
    virtual String^ ToString() override {
        return String::Format("Circle(r={0:F2}) A={1:F2} P={2:F2}", r, Area(), Perimeter());
    }
    virtual void Print() override { Shape::Print(); }
    virtual String^ Serialize() override {
        return String::Format("Circle;{0}", r);
    }
};

public ref class Rectangle sealed : public Shape {
    double w, h;
public:
    Rectangle(double w, double h) {
        if (w <= 0 || h <= 0) throw gcnew ArgumentOutOfRangeException();
        this->w = w; this->h = h;
    }
    virtual double Area() override { return w * h; }
    virtual double Perimeter() override { return 2 * (w + h); }
    virtual String^ ToString() override {
        return String::Format("Rectangle({0:F2}×{1:F2}) A={2:F2} P={3:F2}", w, h, Area(), Perimeter());
    }
    virtual void Print() override { Shape::Print(); }
    virtual String^ Serialize() override {
        return String::Format("Rectangle;{0};{1}", w, h);
    }
};

public ref class Triangle sealed : public Shape {
    double a, b, c;
public:
    Triangle(double a, double b, double c) {
        if (a <= 0 || b <= 0 || c <= 0) throw gcnew ArgumentOutOfRangeException();
        if (a + b <= c || a + c <= b || b + c <= a)
            throw gcnew ArgumentException("Triangle inequality");
        this->a = a; this->b = b; this->c = c;
    }
    virtual double Perimeter() override { return a + b + c; }
    virtual double Area() override {
        double p = Perimeter() / 2.0;
        return Math::Sqrt(p * (p - a) * (p - b) * (p - c));
    }
    virtual String^ ToString() override {
        return String::Format("Triangle({0},{1},{2}) A={3:F2} P={4:F2}", a, b, c, Area(), Perimeter());
    }
    virtual void Print() override { Shape::Print(); }
    virtual String^ Serialize() override {
        return String::Format("Triangle;{0};{1};{2}", a, b, c);
    }

};


Shape^ Shape::Deserialize(String^ line) {
    array<String^>^ parts = line->Split(';');
    String^ type = parts[0];

    if (type == "Circle") {
        return gcnew Circle(Double::Parse(parts[1]));
    }
    else if (type == "Rectangle") {
        return gcnew Rectangle(Double::Parse(parts[1]), Double::Parse(parts[2]));
    }
    else if (type == "Triangle") {
        return gcnew Triangle(Double::Parse(parts[1]), Double::Parse(parts[2]), Double::Parse(parts[3]));
    }
    return nullptr;
}

int main(array<System::String^>^ args)
{

    List<Shape^>^ shapes = gcnew List<Shape^>();


    shapes->Add(gcnew Circle(5.0));
    shapes->Add(gcnew Rectangle(4.0, 6.0));
    shapes->Add(gcnew Triangle(3.0, 4.0, 5.0));
    shapes->Add(gcnew Circle(2.5));
    shapes->Add(gcnew Rectangle(5.0, 5.0));

    Console::WriteLine("FIGURI");
    Console::WriteLine("{0} figur:", shapes->Count);



    double totalArea = 0.0;
    double totalPerimeter = 0.0;


    Console::WriteLine("VIVOD VSEH FIGUR");
    for (int i = 0; i < shapes->Count; i++)
    {
        Console::Write("{0}. ", i + 1);
        shapes[i]->Print();


        totalArea += shapes[i]->Area();
        totalPerimeter += shapes[i]->Perimeter();
    }

    // Вывод суммарных Area и Perimeter
    Console::WriteLine("VIVOD Ploshadi and Perimeter");
    Console::WriteLine("Ploshad vseh figur: {0:F2}", totalArea);
    Console::WriteLine("Perimeter vseh figur: {0:F2}", totalPerimeter);

    Console::WriteLine();
    Console::WriteLine("TREUGOLNIKI");

    int triangleCount = 0;
    double totalTriangleArea = 0.0;
    double totalTrianglePerimeter = 0.0;

    for (int i = 0; i < shapes->Count; i++)
    {
        // Приводим к типу Triangle^ с dynamic_cast
        Triangle^ triangle = dynamic_cast<Triangle^>(shapes[i]);

        if (triangle != nullptr)
        {
            triangleCount++;
            double area = triangle->Area();
            double perimeter = triangle->Perimeter();
            totalTriangleArea += area;
            totalTrianglePerimeter += perimeter;

            Console::WriteLine("Figura {0} treugolnik: Area={1:F2}, Perimeter={2:F2}",
                i + 1, area, perimeter);
            double averageTriangleArea = totalTriangleArea / triangleCount;
            Console::WriteLine("Srednyaya ploshad treugolnikov: {0:F2}", averageTriangleArea);
        }
        else {}
    }


    Console::WriteLine("\n=== SERIALIZATION ===");
    StreamWriter^ writer = gcnew StreamWriter("shapes.txt");
    for each(Shape ^ shape in shapes) {
        writer->WriteLine(shape->Serialize());
    }
    writer->Close();
    Console::WriteLine("Saved to shapes.txt");

    Console::WriteLine("\n=== DESERIALIZATION ===");
    StreamReader^ reader = gcnew StreamReader("shapes.txt");
    String^ line;
    while ((line = reader->ReadLine()) != nullptr) {
        try {
            Shape^ shape = Shape::Deserialize(line);
            Console::WriteLine("Loaded: {0}", shape);
        }
        catch (Exception^ ex)
        {
            Console::WriteLine("Error: {0}", ex->Message);
            return 1;
        }
    }
    Console::WriteLine("\nPress Enter to exit...");
    Console::ReadLine();
    return 0;
}

