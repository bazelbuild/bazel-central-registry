Feature: Calculator

  Scenario Outline: Add two numbers
    Given A new calculator
    When I add <a> and <b>
    Then The result is <sum>

    Examples:
      | a | b | sum |
      | 1 | 2 | 3   |
      | 4 | 5 | 9   |
