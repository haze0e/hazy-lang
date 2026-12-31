#pragma once
#include "Expr.hpp"
#include "evaluate.hpp"
#include "tokens.hpp"
#include <iostream>
#include <memory>

class Stmt {
public:
  virtual ~Stmt() = default;
  virtual void execute(Evaluator &evaluator) const = 0;
  virtual std::string toString() const = 0;
};

class VarStmt : public Stmt {
public:
  const token name;
  const std::unique_ptr<Expr> initializer;
  VarStmt(token name, std::unique_ptr<Expr> initializer)
      : name(std::move(name)), initializer(std::move(initializer)) {}
  void execute(Evaluator &evaluator) const override {
    std::any value;
    if (initializer != nullptr) {
      value = initializer->accept(evaluator);
    }
    evaluator.environment->define(name.lexeme, value);
  }

  std::string toString() const override {
    return "var:" + name.lexeme + "\n" +
           "value:" + (initializer ? initializer->toString() : "nil");
  }
};

class PrintStmt : public Stmt {
public:
  const std::unique_ptr<Expr> expression;

  PrintStmt(std::unique_ptr<Expr> expression)
      : expression(std::move(expression)) {}

  void execute(Evaluator &evaluator) const override {
    std::any result = expression->accept(evaluator);

    if (!result.has_value()) {
      std::cout << "nil" << std::endl;
    } else if (result.type() == typeid(double)) {
      std::cout << std::any_cast<double>(result) << std::endl;
    } else if (result.type() == typeid(bool)) {
      std::cout << (std::any_cast<bool>(result) ? "true" : "false")
                << std::endl;
    } else if (result.type() == typeid(std::string)) {
      std::cout << std::any_cast<std::string>(result) << std::endl;
    } else {
      std::cout << "unknown type" << std::endl;
    }
  }

  std::string toString() const override {
    return "(print " + expression->toString() + ")";
  }
};

class BlockStmt : public Stmt {
public:
  const std::vector<std::unique_ptr<Stmt>> statements;
  BlockStmt(std::vector<std::unique_ptr<Stmt>> statements)
      : statements(std::move(statements)) {}

  void execute(Evaluator &evaluator) const override {
    std::shared_ptr<Environment> previous = evaluator.environment;

    try {
      evaluator.environment = std::make_shared<Environment>(previous);
      for (const auto &stmt : statements) {
        stmt->execute(evaluator);
      }

    } catch (...) {
      evaluator.environment = previous;
      throw;
    }

    evaluator.environment = previous;
  }

  std::string toString() const override { return "(block)"; }
};

class ExpressionStmt : public Stmt {
public:
  const std::unique_ptr<Expr> expression;

  ExpressionStmt(std::unique_ptr<Expr> expression)
      : expression(std::move(expression)) {}

  void execute(Evaluator &evaluator) const override {
    expression->accept(evaluator);
  }

  std::string toString() const override { return expression->toString(); }
};
