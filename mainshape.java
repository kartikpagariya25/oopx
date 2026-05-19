import java.util.*;

class Shape{
    void area()
    {
        System.out.println("Area of Shape: ");
    }
}

class Circle extends Shape{
    double radius;
    void area()
    {
        double a = 3.14*radius*radius;
        System.out.println("Area of Circle is: "+a);
    }
}


class Triangle extends Shape{
    double base;
    double height;

    void area()
    {
        double a = 0.5*base*height;
        System.out.println("Area of triangle:"+a);
    }
}

class Rectangle extends Shape{
    double length;
    double breadth;
    void area()
    {
        double a = length*breadth;
        System.out.println("Area of Rectangle: "+a);
    }
}

public class mainshape
{
    public static void main(String[] args)
    {
        Scanner sc = new Scanner(System.in);
        Shape s = new Shape();

        Circle c = new Circle();
        System.out.println("Enter the Radius: ");
        c.radius = sc.nextDouble();
        s = c;
        s.area();

        Triangle t = new Triangle();
        System.out.println("Enter the base and height: ");
        t.base = sc.nextDouble();
        t.height = sc.nextDouble();
        s = t;
        s.area();


        Rectangle r = new Rectangle();
        System.out.println("Enter the breadth and length: ");
        r.breadth = sc.nextDouble();
        r.length = sc.nextDouble();
        s = r;
        s.area();

        sc.close();
    }
}