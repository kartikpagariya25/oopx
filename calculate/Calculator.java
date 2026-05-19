package calculate;
public class Calculator {
    int add(int a, int b) {
        return a + b;
    }
    int add(int a, int b, int c)
    {
        return a + b + c;
    }
    double add(double a, double b)
    {
        return a + b;
    }
}

class CalculatorTest {
    public static void main(String[] args) {
        Calculator calculator = new Calculator();
        System.out.println(calculator.add(2, 3)); // Output: 5
        System.out.println(calculator.add(1, 2, 3)); // Output: 6
        System.out.println(calculator.add(2.5, 3.5)); // Output: 6.0
    }
}