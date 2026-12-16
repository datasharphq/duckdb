/*
 * Tag statements name a snapshot of a table, or remove that name:
 *
 *   ALTER TABLE t CREATE TAG [IF NOT EXISTS] 'name' [AS OF VERSION id] [RETAIN n DAYS|HOURS|MINUTES]
 *   ALTER TABLE t CREATE OR REPLACE TAG 'name' [AS OF VERSION id] [RETAIN ...]
 *   ALTER TABLE t REPLACE TAG 'name' [AS OF VERSION id] [RETAIN ...]
 *   ALTER TABLE t DROP TAG [IF EXISTS] 'name'
 */
TagStmt:
			ALTER TABLE relation_expr CREATE_P TAG Sconst opt_tag_version opt_tag_retain
				{
					PGTagStmt *n = makeNode(PGTagStmt);
					n->relation = $3;
					n->action = PG_TAG_CREATE;
					n->name = $6;
					n->version = $7;
					n->retain = $8;
					$$ = (PGNode *)n;
				}
			| ALTER TABLE relation_expr CREATE_P TAG IF_P NOT EXISTS Sconst opt_tag_version opt_tag_retain
				{
					PGTagStmt *n = makeNode(PGTagStmt);
					n->relation = $3;
					n->action = PG_TAG_CREATE_IF_NOT_EXISTS;
					n->name = $9;
					n->version = $10;
					n->retain = $11;
					$$ = (PGNode *)n;
				}
			| ALTER TABLE relation_expr CREATE_P OR REPLACE TAG Sconst opt_tag_version opt_tag_retain
				{
					PGTagStmt *n = makeNode(PGTagStmt);
					n->relation = $3;
					n->action = PG_TAG_CREATE_OR_REPLACE;
					n->name = $8;
					n->version = $9;
					n->retain = $10;
					$$ = (PGNode *)n;
				}
			| ALTER TABLE relation_expr REPLACE TAG Sconst opt_tag_version opt_tag_retain
				{
					PGTagStmt *n = makeNode(PGTagStmt);
					n->relation = $3;
					n->action = PG_TAG_REPLACE;
					n->name = $6;
					n->version = $7;
					n->retain = $8;
					$$ = (PGNode *)n;
				}
			| ALTER TABLE relation_expr DROP TAG Sconst
				{
					PGTagStmt *n = makeNode(PGTagStmt);
					n->relation = $3;
					n->action = PG_TAG_DROP;
					n->name = $6;
					n->version = NULL;
					n->retain = NULL;
					$$ = (PGNode *)n;
				}
			| ALTER TABLE relation_expr DROP TAG IF_P EXISTS Sconst
				{
					PGTagStmt *n = makeNode(PGTagStmt);
					n->relation = $3;
					n->action = PG_TAG_DROP_IF_EXISTS;
					n->name = $8;
					n->version = NULL;
					n->retain = NULL;
					$$ = (PGNode *)n;
				}
		;

/* AS OF VERSION: the snapshot id, which may not fit in an int. */
opt_tag_version:
			AS OF VERSION_P NumericOnly		{ $$ = (PGNode *)$4; }
			| /* EMPTY */					{ $$ = NULL; }
		;

/* RETAIN: how long the tag is kept, in milliseconds. */
opt_tag_retain:
			RETAIN Iconst tag_retain_unit	{ $$ = (PGNode *)makeInteger((long)$2 * $3); }
			| /* EMPTY */					{ $$ = NULL; }
		;

tag_retain_unit:
			DAY_P							{ $$ = 86400000L; }
			| DAYS_P						{ $$ = 86400000L; }
			| HOUR_P						{ $$ = 3600000L; }
			| HOURS_P						{ $$ = 3600000L; }
			| MINUTE_P						{ $$ = 60000L; }
			| MINUTES_P						{ $$ = 60000L; }
		;
