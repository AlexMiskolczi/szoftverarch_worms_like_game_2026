using Microsoft.EntityFrameworkCore.Migrations;

#nullable disable

namespace Worms.Server.Data.Migrations
{
    /// <inheritdoc />
    [Migration("20261122170000_AddMaps")]
    public partial class AddMaps : Migration
    {
        /// <inheritdoc />
        protected override void Up(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.CreateTable(
                name: "Maps",
                columns: table => new
                {
                    Id = table.Column<string>(type: "nvarchar(64)", maxLength: 64, nullable: false),
                    Width = table.Column<float>(type: "real", nullable: false),
                    Height = table.Column<float>(type: "real", nullable: false),
                    ControlPointsJson = table.Column<string>(type: "nvarchar(4000)", maxLength: 4000, nullable: false)
                },
                constraints: table =>
                {
                    table.PrimaryKey("PK_Maps", x => x.Id);
                });

            migrationBuilder.InsertData(
                table: "Maps",
                columns: new[] { "Id", "Width", "Height", "ControlPointsJson" },
                values: new object[]
                {
                    "default",
                    20f,
                    20f,
                    """[{"x":0,"y":1},{"x":-4,"y":1},{"x":4,"y":1}]"""
                });
        }

        /// <inheritdoc />
        protected override void Down(MigrationBuilder migrationBuilder)
        {
            migrationBuilder.DropTable(name: "Maps");
        }
    }
}
