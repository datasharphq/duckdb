//===----------------------------------------------------------------------===//
//                         DuckDB
//
// duckdb/parser/statement/tag_statement.hpp
//
//
//===----------------------------------------------------------------------===//

#pragma once

#include "duckdb/parser/qualified_name.hpp"
#include "duckdb/parser/sql_statement.hpp"

namespace duckdb {

//! What a tag statement does.
enum class TagAction : uint8_t {
	//! CREATE TAG: fails when the tag exists.
	CREATE,
	//! CREATE TAG IF NOT EXISTS: keeps an existing tag.
	CREATE_IF_NOT_EXISTS,
	//! CREATE OR REPLACE TAG.
	CREATE_OR_REPLACE,
	//! REPLACE TAG: fails when the tag is absent.
	REPLACE,
	//! DROP TAG: fails when the tag is absent.
	DROP,
	//! DROP TAG IF EXISTS.
	DROP_IF_EXISTS
};

//! ALTER TABLE <table> {CREATE [OR REPLACE] | REPLACE | DROP} TAG ...: name a
//! snapshot of a table, or remove that name.
class TagStatement : public SQLStatement {
public:
	static constexpr const StatementType TYPE = StatementType::TAG_STATEMENT;

public:
	TagStatement(QualifiedName table_p, TagAction action_p, string tag_p);

protected:
	TagStatement(const TagStatement &other) = default;

public:
	unique_ptr<SQLStatement> Copy() const override;
	string ToString() const override;

	//! The table the tag belongs to.
	QualifiedName table;
	TagAction action;
	//! The tag's name.
	string tag;
	//! AS OF VERSION: whether a snapshot was named, and its id.
	bool has_snapshot_id = false;
	int64_t snapshot_id = 0;
	//! RETAIN: whether a retention was given, and its length in milliseconds.
	bool has_retain = false;
	int64_t retain_ms = 0;
};

} // namespace duckdb
