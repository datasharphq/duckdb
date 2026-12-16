#include "duckdb/common/exception/parser_exception.hpp"
#include "duckdb/common/operator/cast_operators.hpp"
#include "duckdb/parser/statement/tag_statement.hpp"
#include "duckdb/parser/transformer.hpp"

namespace duckdb {

static TagAction TransformTagAction(duckdb_libpgquery::PGTagAction action) {
	switch (action) {
	case duckdb_libpgquery::PG_TAG_CREATE:
		return TagAction::CREATE;
	case duckdb_libpgquery::PG_TAG_CREATE_IF_NOT_EXISTS:
		return TagAction::CREATE_IF_NOT_EXISTS;
	case duckdb_libpgquery::PG_TAG_CREATE_OR_REPLACE:
		return TagAction::CREATE_OR_REPLACE;
	case duckdb_libpgquery::PG_TAG_REPLACE:
		return TagAction::REPLACE;
	case duckdb_libpgquery::PG_TAG_DROP:
		return TagAction::DROP;
	case duckdb_libpgquery::PG_TAG_DROP_IF_EXISTS:
		return TagAction::DROP_IF_EXISTS;
	}
	throw InternalException("unknown tag action");
}

//! The snapshot id of AS OF VERSION: an integer the lexer read either as an
//! int or, past the int range, as the text of a float constant.
static int64_t TransformSnapshotId(duckdb_libpgquery::PGValue &value) {
	if (value.type == duckdb_libpgquery::T_PGInteger) {
		return value.val.ival;
	}
	D_ASSERT(value.type == duckdb_libpgquery::T_PGFloat);
	int64_t snapshot_id;
	if (!TryCast::Operation<string_t, int64_t>(string_t(value.val.str), snapshot_id, true)) {
		throw ParserException("AS OF VERSION takes an integer snapshot id, not %s", value.val.str);
	}
	return snapshot_id;
}

unique_ptr<SQLStatement> Transformer::TransformTag(duckdb_libpgquery::PGTagStmt &stmt) {
	auto result = make_uniq<TagStatement>(TransformQualifiedName(*stmt.relation), TransformTagAction(stmt.action),
	                                      string(stmt.name));
	if (stmt.version) {
		result->has_snapshot_id = true;
		result->snapshot_id = TransformSnapshotId(*PGPointerCast<duckdb_libpgquery::PGValue>(stmt.version));
	}
	if (stmt.retain) {
		result->has_retain = true;
		result->retain_ms = PGPointerCast<duckdb_libpgquery::PGValue>(stmt.retain)->val.ival;
	}
	return std::move(result);
}

} // namespace duckdb
