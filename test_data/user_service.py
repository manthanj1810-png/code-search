class UserService:
    def __init__(self, db):
        self.db = db

    def get_user_name(self, user_id):
        """Fetch the display name for a user by id."""
        user = self.db.find_user(user_id)
        return user.name if user else None

    def search_users(self, query):
        """Search users by partial name match."""
        return [u for u in self.db.all_users() if query.lower() in u.name.lower()]